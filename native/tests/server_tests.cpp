#include <arpa/inet.h>
#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <cmath>
#include <sstream>
#include "shared/economy.h"
#include "shared/flight.h"
#include "shared/tls.h"
#include <map>
#include <memory>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <netinet/in.h>
#include <poll.h>
#include <string>
#include <thread>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <vector>
#include <unistd.h>

namespace {
helion::tls::Context tlsContext(nullptr, SSL_CTX_free);
std::map<int, std::unique_ptr<helion::tls::Connection>> connections;
void closeConnection(int fd) { connections.erase(fd); close(fd); }
ssize_t tlsSend(int fd, const void* bytes, std::size_t size, int) {
  return connections.at(fd)->sendAll(std::string(static_cast<const char*>(bytes),size)) ? static_cast<ssize_t>(size) : -1;
}
pid_t childPid = -1;
pid_t competingPid = -1;
std::string testFile;
std::string testDirectory;

void cleanup() {
  if (competingPid > 0) {
    kill(competingPid, SIGTERM);
    waitpid(competingPid, nullptr, 0);
    competingPid = -1;
  }
  if (childPid > 0) {
    kill(childPid, SIGTERM);
    waitpid(childPid, nullptr, 0);
    childPid = -1;
  }
  if (!testFile.empty()) unlink(testFile.c_str());
  if (!testFile.empty()) unlink((testFile + ".lock").c_str());
  if (!testFile.empty()) unlink((testFile + ".status.json").c_str());
  if (!testFile.empty()) unlink((testFile + ".pre-g2").c_str());
  if (!testDirectory.empty()) rmdir(testDirectory.c_str());
}

void check(bool condition, const char* label) {
  if (!condition) { std::cerr << "FAILED: " << label << '\n'; cleanup(); std::exit(1); }
}

std::string responseField(const std::string& response, const std::string& key) {
  const auto start = response.find(key);
  if (start == std::string::npos) return {};
  const auto value = start + key.size();
  const auto end = response.find_first_of(" \r\n", value);
  return response.substr(value, end == std::string::npos ? std::string::npos : end - value);
}

std::size_t occurrences(const std::string& value, const std::string& needle) {
  std::size_t count = 0, start = 0;
  while ((start = value.find(needle, start)) != std::string::npos) { ++count; start += needle.size(); }
  return count;
}

int freePort() {
  const int fd = socket(AF_INET, SOCK_STREAM, 0);
  check(fd >= 0, "test socket");
  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  check(bind(fd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == 0, "ephemeral port");
  socklen_t length = sizeof(address);
  check(getsockname(fd, reinterpret_cast<sockaddr*>(&address), &length) == 0, "assigned port");
  const int port = ntohs(address.sin_port);
  close(fd);
  return port;
}

int connectTo(int port, bool encrypted = true) {
  const int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) return -1;
  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  address.sin_port = htons(static_cast<uint16_t>(port));
  if (connect(fd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == 0) {
    if (!encrypted) return fd;
    try {
      auto connection = std::make_unique<helion::tls::Connection>(tlsContext.get(),fd);
      connection->handshake(false,"127.0.0.1");
      connections.emplace(fd,std::move(connection));
      return fd;
    } catch (...) { close(fd); return -1; }
  }
  close(fd);
  return -1;
}

std::string receiveUntil(int fd, const std::string& needle, int maxReads = 40) {
  std::string received;
  const auto hasCompleteMatch = [&received, &needle] {
    const auto match = received.find(needle);
    return match != std::string::npos && received.find('\n', match) != std::string::npos;
  };
  for (int i = 0; i < maxReads && !hasCompleteMatch(); ++i) {
    char bytes[1024];
    const ssize_t count = connections.at(fd)->receive(bytes, sizeof(bytes), 100);
    if (count < 0 && errno == ETIMEDOUT) continue;
    if (count <= 0) break;
    received.append(bytes, static_cast<std::size_t>(count));
  }
  return received;
}

std::string command(int fd,const std::string& value,const std::string& expected,
                    int maxReads = 40) {
  const auto bytes=value+"\n";
  check(tlsSend(fd,bytes.data(),bytes.size(),0)==static_cast<ssize_t>(bytes.size()),"send gameplay command");
  const auto response=receiveUntil(fd,expected,maxReads);
  if (response.find(expected)==std::string::npos)
    std::cerr << "command=" << value << " expected=" << expected << " received=" << response << '\n';
  check(response.find(expected)!=std::string::npos,"expected gameplay response");
  return response;
}

std::string expectPersistenceFailure(int fd, const std::string& value) {
  const std::string movedDirectory = testDirectory + ".away";
  check(rename(testDirectory.c_str(), movedDirectory.c_str()) == 0, "make save unavailable for rollback");
  const std::string bytes = value + "\n";
  check(tlsSend(fd, bytes.data(), bytes.size(), 0) == static_cast<ssize_t>(bytes.size()), "send rollback command");
  const auto response = receiveUntil(fd, "ERR persistence-failed");
  check(rename(movedDirectory.c_str(), testDirectory.c_str()) == 0, "restore save directory after rollback");
  if (response.find("ERR persistence-failed") == std::string::npos)
    std::cerr << "rollback command=" << value << " received=" << response << '\n';
  check(response.find("ERR persistence-failed") != std::string::npos, "durable action rolls back on save failure");
  return response;
}

helion::flight::State flightState(int fd) {
  const auto response=command(fd,"FLIGHT","FLIGHT ");
  const auto start=response.find("FLIGHT ");
  const auto end=response.find('\n',start);
  helion::flight::State state; int credits=0,xp=0;
  const bool valid = helion::flight::readSnapshot(response.substr(start,end-start),state,credits,xp);
  if (!valid)
    std::cerr << "invalid flight response: " << response << '\n';
  check(valid,"valid live flight state");
  return state;
}

void waitForWeaponReady(int fd) {
  int readySamples = 0;
  for (int attempt = 0; attempt < 50; ++attempt) {
    // A rejected unknown target is side-effect free and always includes combat
    // status; FLIGHT includes that extension only when combat events are queued.
    auto response = command(fd, "FIRE INVALID-TARGET", "ERR invalid-target");
    const auto rejection = response.rfind("ERR invalid-target");
    auto start = response.find("COMBAT STATUS ", rejection);
    if (start == std::string::npos || response.find('\n', start) == std::string::npos) {
      response += receiveUntil(fd, "COMBAT STATUS ");
      start = response.find("COMBAT STATUS ", rejection);
    }
    check(start != std::string::npos, "rejected target returns authoritative combat status");
    const auto end = response.find('\n', start);
    helion::flight::State state;
    check(helion::flight::readCombatStatus(response.substr(start, end - start), state),
          "valid authoritative weapon cooldown status");
    readySamples = state.weaponCooldown <= 0 ? readySamples + 1 : 0;
    // Two samples span a tick and avoid treating a rounded near-zero as ready.
    if (readySamples == 2) return;
    usleep(100000);
  }
  check(false, "authoritative weapon cooldown expires before the next shot");
}

void flyTo(int fd,double x,double y) {
  for(int i=0;i<400;++i) {
    const auto s=flightState(fd);
    const double distance=std::hypot(x-s.x,y-s.y);
    if(distance<30 && helion::flight::speed(s)<12) {
      command(fd,"INPUT 0 0 1","FLIGHT "); return;
    }
    const double delta=std::remainder(std::atan2(-(x-s.x),y-s.y)-s.yaw,2*helion::flight::kPi);
    const int turn=std::abs(delta)<0.08 ? 0 : delta>0 ? 1 : -1;
    const bool brake=distance<45 || std::abs(delta)>0.35;
    command(fd,"INPUT "+std::to_string(!brake)+" "+std::to_string(turn)+" "+std::to_string(brake),"FLIGHT ");
    usleep(50000);
  }
  check(false,"live flight reaches destination");
}

void migrateFixture(char** argv, const std::string& data) {
  chmod(data.c_str(), 0600);
  const auto migration = fork(); check(migration >= 0, "fork explicit offline fixture migration");
  if (migration == 0) {
    execl(argv[1], argv[1], "4242", data.c_str(), "--cert", argv[2], "--key", argv[3],
      "--inventory-migration", "apply", static_cast<char*>(nullptr));
    _exit(127);
  }
  int status = 0;
  check(waitpid(migration, &status, 0) == migration && WIFEXITED(status) && WEXITSTATUS(status) == 0,
    "disposable legacy fixture passes explicit offline G2 migration");
}
} // namespace

int main(int argc, char** argv) {
  check(argc == 4, "server executable and certificate paths");
  std::signal(SIGPIPE,SIG_IGN);
  tlsContext = helion::tls::clientContext(argv[2]);
  char directory[] = "helion-server-test-XXXXXX";
  check(mkdtemp(directory) != nullptr, "temporary test directory");
  const std::string data = std::string(directory) + "/synthetic.db";
  testDirectory = directory;
  testFile = data;
  {
    std::ofstream fixture(data);
    fixture << "P\tpilot	legacy-pass-one	Pilot One\n";
    fixture << "P\twingman	$legacy-pass-two	Wingman Two\tfree-traders\tsidewinder\t50000\t0\n";
  }
  const int port = freePort();
  const std::string portText = std::to_string(port);
  migrateFixture(argv, data);
  const pid_t child = fork();
  check(child >= 0, "fork test server");
  if (child == 0) {
    execl(argv[1], argv[1], portText.c_str(), data.c_str(), "--max-clients", "1", "--cert", argv[2], "--key", argv[3], static_cast<char*>(nullptr));
    _exit(127);
  }
  childPid = child;

  int first = -1;
  for (int i = 0; i < 80 && first < 0; ++i) {
    usleep(50000);
    first = connectTo(port);
  }
  check(first >= 0, "server starts after migration");
  check(receiveUntil(first, "INFO commands=").find("WELCOME Helion/2") != std::string::npos, "version greeting");
  command(first,"LAUNCH","ERR login-required");
  command(first,"GALAXY","ERR login-required");
  // A different port must not bypass exclusive ownership of the same save.
  const std::string otherPort = std::to_string(freePort());
  competingPid = fork();
  check(competingPid >= 0, "fork competing server");
  if (competingPid == 0) {
    execl(argv[1], argv[1], otherPort.c_str(), data.c_str(), "--cert", argv[2], "--key", argv[3], static_cast<char*>(nullptr));
    _exit(127);
  }
  int competingStatus = 0;
  pid_t competingResult = 0;
  for (int i = 0; i < 80 && competingResult == 0; ++i) {
    usleep(50000);
    competingResult = waitpid(competingPid, &competingStatus, WNOHANG);
  }
  check(competingResult == competingPid && WIFEXITED(competingStatus) && WEXITSTATUS(competingStatus) != 0,
        "second server cannot open the same persistence file");
  competingPid = -1;
  const int second = connectTo(port, false);
  check(second >= 0, "second socket connects");
  pollfd busy{second,POLLIN,0};
  check(poll(&busy,1,1000)>0,"overload closes promptly");
  char closed;
  check(recv(second,&closed,1,0)==0,"overload does not emit plaintext");
  close(second);

  const std::string login = "LOGIN pilot legacy-pass-one\n";
  check(tlsSend(first, login.data(), login.size(), 0) == static_cast<ssize_t>(login.size()), "send legacy login");
  check(receiveUntil(first, "OK LOGIN").find("OK LOGIN user=pilot") != std::string::npos,
        "legacy persistence without mission objective field loads");
  check(flightState(first).docked, "legacy commander starts docked");
  check(command(first, "SHIPYARD LIST", "SHIPYARD END").find("name=Driftjack") != std::string::npos,
        "nameless legacy profile receives a Driftjack default without a schema change");
  command(first,"LAUNCH","OK LAUNCHED");
  command(first,"INPUT 1 0 0","FLIGHT ");
  usleep(200000);
  const auto pilotFlightProfile = command(first,"PROFILE","PROFILE");
  check(pilotFlightProfile.find("max-fuel=100") != std::string::npos &&
        pilotFlightProfile.find(" fuel=100") == std::string::npos,
        "authoritative thrust consumes fuel");
  flyTo(first,0,35);
  command(first,"DOCK","TRANSACTION DOCK_SALE");
  check(command(first,"REFUEL","TRANSACTION REFUEL").find("OK REFUELED") != std::string::npos,
        "docked commander can purchase server-priced fuel");
  check(command(first,"OUTFIT BUY engine-efficient","TRANSACTION MODULE_PURCHASE").find("credits=700") != std::string::npos,
        "server prices module purchase");
  command(first,"OUTFIT FIT engine-efficient","OK MODULE FIT");
  command(first,"OUTFIT FIT pulse-laser","ERR module-not-owned");
  expectPersistenceFailure(first,"OUTFIT BUY pulse-laser");
  const auto failedPurchaseLoadout = command(first,"OUTFIT LIST","LOADOUT");
  const auto failedLoadoutStart = failedPurchaseLoadout.find("LOADOUT ");
  const auto failedLoadoutEnd = failedPurchaseLoadout.find('\n', failedLoadoutStart);
  check(failedLoadoutStart != std::string::npos &&
        failedPurchaseLoadout.substr(failedLoadoutStart, failedLoadoutEnd - failedLoadoutStart).find("pulse-laser") == std::string::npos,
        "failed module purchase rolls back ownership");
  check(command(first,"OUTFIT BUY pulse-laser","TRANSACTION MODULE_PURCHASE").find("credits=650") != std::string::npos,
        "combat module purchase is server-priced");
  command(first,"OUTFIT FIT pulse-laser","OK MODULE FIT");
  check(command(first,"OUTFIT LIST","LOADOUT").find("fitted-engine=engine-efficient") != std::string::npos,
        "module fit is visible");
  command(first,"LAUNCH","OK LAUNCHED");
  check(command(first,"FIRE RAIDER-1","ERR target-out-of-range").find("ERR target-out-of-range") != std::string::npos,
        "server enforces weapon range");
  flyTo(first,0,220);
  usleep(2500000);
  const auto combatDamaged = flightState(first);
  check(combatDamaged.hull < combatDamaged.maxHull && !combatDamaged.destroyed,
        "hostile NPC applies authoritative hull damage");
  waitForWeaponReady(first);
  expectPersistenceFailure(first,"FIRE RAIDER-1");
  const auto failedShotContacts = command(first,"CONTACTS","CONTACT RAIDER-1 hostile");
  check(failedShotContacts.find("RAIDER-1 hostile") != std::string::npos &&
        failedShotContacts.find(" 100 100") != std::string::npos,
        "failed shot rolls back target hull state");
  check(failedShotContacts.find("criminal.red_wake Red_Wake") != std::string::npos,
        "hostile contact exposes Red Wake affiliation");
  waitForWeaponReady(first);
  const auto firstHit = command(first,"FIRE RAIDER-1","COMBAT HIT");
  check(firstHit.find("damage=25") != std::string::npos, "server calculates laser damage");
  command(first,"FIRE RAIDER-1","ERR weapon-cooldown");
  for (int shot = 1; shot < 4; ++shot) {
    waitForWeaponReady(first);
    if (shot == 3) {
      expectPersistenceFailure(first,"FIRE RAIDER-1");
      const auto failedRewardProfile = command(first,"PROFILE","PROFILE");
      check(failedRewardProfile.find("salvage=0") != std::string::npos &&
            failedRewardProfile.find("authority.kepler=0:Neutral") != std::string::npos &&
            failedRewardProfile.find("criminal.red_wake=0:Neutral") != std::string::npos,
            "failed combat reward rolls back reputation and salvage");
    }
    const auto hit = command(first,"FIRE RAIDER-1",shot == 3 ? "COMBAT DESTROYED" : "COMBAT HIT");
    check(hit.find("damage=25") != std::string::npos, "server applies fixed weapon damage");
  }
  const auto combatReward = command(first,"FIRE RAIDER-1","ERR target-destroyed");
  check(combatReward.find("ERR target-destroyed") != std::string::npos,
        "destroyed target cannot pay a second reward");
  const auto combatProfile = command(first,"PROFILE","PROFILE");
  check(combatProfile.find("salvage=1") != std::string::npos &&
        combatProfile.find("experience=25") != std::string::npos &&
        combatProfile.find("authority.kepler=5:Neutral") != std::string::npos &&
        combatProfile.find("criminal.red_wake=-10:Neutral") != std::string::npos,
        "combat reward persists as credits XP and salvage");
  const auto combatGalnet = command(first,"GALNET","GALNET END");
  check(combatGalnet.find("id=red-wake-kepler-activity") != std::string::npos &&
        combatGalnet.find("id=red-wake-raider-defeated") != std::string::npos &&
        combatGalnet.find("id=kepler-security-response") != std::string::npos,
        "combat transitions publish deterministic GalNet events");
  flyTo(first,0,35);
  command(first,"DOCK","TRANSACTION DOCK_SALE");
  const std::string wingmanLogin = "LOGIN wingman $legacy-pass-two\n";
  check(tlsSend(first, wingmanLogin.data(), wingmanLogin.size(), 0) == static_cast<ssize_t>(wingmanLogin.size()),
        "login funded legacy shipyard commander");
  check(receiveUntil(first, "OK LOGIN").find("OK LOGIN user=wingman") != std::string::npos,
        "shipyard commander authenticates");
  const auto keplerInventory = command(first, "SHIPYARD LIST", "SHIPYARD END");
  check(keplerInventory.find("id=TITAN_MULE manufacturer=Titan_Forge") != std::string::npos &&
        keplerInventory.find("id=COMPACT_MILITIA") != std::string::npos &&
        keplerInventory.find("id=ASTER_RAPTOR") == std::string::npos &&
        keplerInventory.find("hull=SIDEWINDER") != std::string::npos &&
        keplerInventory.find("variant=CIVILIAN") != std::string::npos,
        "Kepler inventory and owned starter are authoritative");
  command(first, "SHIPYARD BUY NOT_A_HULL", "ERR unknown-hull");
  command(first, "SHIPYARD BUY ASTER_RAPTOR", "ERR hull-unavailable");
  expectPersistenceFailure(first, "SHIPYARD BUY TITAN_MULE");
  check(command(first, "PROFILE", "PROFILE").find("credits=50000") != std::string::npos,
        "failed ship purchase rolls back credits");
  const auto purchase = command(first, "SHIPYARD BUY TITAN_MULE", "TRANSACTION SHIP_PURCHASE");
  const std::string muleId = responseField(purchase, "instance=");
  check(!muleId.empty() && purchase.find("hull=TITAN_MULE") != std::string::npos &&
        purchase.find("credits=2800") != std::string::npos, "ship purchase succeeds with server price");
  command(first, "SHIPYARD BUY TITAN_MULE", "ERR ship-already-owned");
  check(command(first, "PROFILE", "PROFILE").find("credits=47200") != std::string::npos,
        "replayed purchase cannot charge twice");
  const auto ownedBeforeSwitch = command(first, "SHIPYARD OWNED", "SHIPYARD END");
  const auto sidewinderMarker = ownedBeforeSwitch.find("hull=SIDEWINDER");
  check(sidewinderMarker != std::string::npos, "owned starter remains after purchase");
  const auto sidewinderLineStart = ownedBeforeSwitch.rfind("OWNEDSHIP ", sidewinderMarker);
  const std::string sidewinderId = responseField(ownedBeforeSwitch.substr(sidewinderLineStart), "instance=");
  check(command(first, "SHIPYARD SWITCH " + muleId, "OK SHIP ACTIVE").find("hull=TITAN_MULE") != std::string::npos,
        "owned ship can become active at its station");
  const auto muleOutfitting = command(first, "OUTFIT LIST", "LOADOUT");
  check(muleOutfitting.find("MODULE id=pulse-laser") != std::string::npos &&
        muleOutfitting.find("compatible=0 reason=slot-type-unavailable") != std::string::npos,
        "server reports physical module compatibility for the active hull");
  command(first, "OUTFIT BUY pulse-laser", "ERR module-incompatible reason=slot-type-unavailable");
  command(first, "BUY food 7", "OK BOUGHT");
  command(first, "BUY parts 7", "OK BOUGHT");
  command(first, "BUY food 1", "ERR cargo-full");
  check(command(first, "FLIGHT", "ACTIVE SHIP").find("cargo-capacity=14") != std::string::npos,
        "active Mule enforces and reports its fourteen-ton hold");
  command(first, "LAUNCH", "OK LAUNCHED");
  command(first, "SHIPYARD SWITCH " + sidewinderId, "ERR dock-required");
  command(first, "RECOVER", "ERR recovery-not-required");
  closeConnection(first);
  first = -1;
  for (int i = 0; i < 40 && first < 0; ++i) {
    usleep(50000);
    first = connectTo(port);
    if (first >= 0 && receiveUntil(first, "INFO commands=").find("WELCOME Helion/2") == std::string::npos) {
      closeConnection(first); first = -1;
    }
  }
  check(first >= 0, "reconnect after ship purchase");
  check(tlsSend(first, wingmanLogin.data(), wingmanLogin.size(), 0) == static_cast<ssize_t>(wingmanLogin.size()),
        "relogin purchased fleet");
  check(receiveUntil(first, "OK LOGIN").find("OK LOGIN user=wingman") != std::string::npos,
        "purchased fleet owner reconnects");
  const auto reconnectedFleet = command(first, "PROFILE", "PROFILE");
  check(reconnectedFleet.find("active-ship-id=" + muleId) != std::string::npos &&
        reconnectedFleet.find("hull-id=TITAN_MULE") != std::string::npos &&
        reconnectedFleet.find("owned-ships=2") != std::string::npos,
        "owned and active ships survive reconnect");
  check(tlsSend(first, login.data(), login.size(), 0) == static_cast<ssize_t>(login.size()), "restore pilot session");
  check(receiveUntil(first, "OK LOGIN").find("OK LOGIN user=pilot") != std::string::npos,
        "pilot session resumes after fleet test");
  const std::string create = "CREATE explorer synthetic-password Explorer One\n";
  check(tlsSend(first, create.data(), create.size(), 0) == static_cast<ssize_t>(create.size()), "create durable profile");
  check(receiveUntil(first, "OK CREATED").find("OK CREATED user=explorer") != std::string::npos,
        "profile saved successfully");
  const auto starter = flightState(first);
  check(starter.docked && starter.cargo == 0 && starter.hull == starter.maxHull,
        "new account starts docked and ready");
  const auto neutralProfile = command(first,"PROFILE","PROFILE");
  check(neutralProfile.find("ship=sidewinder") != std::string::npos &&
        neutralProfile.find("credits=1500") != std::string::npos,
        "new starter retains legacy profile identity and acquisition grant");
  check(command(first, "SHIPYARD LIST", "SHIPYARD END").find("hull=SIDEWINDER name=Driftjack") != std::string::npos,
        "new commander owns a Driftjack with the stable hull identifier");
  check(neutralProfile.find("authority.kepler=0:Neutral") != std::string::npos &&
        neutralProfile.find("corp.orion=0:Neutral") != std::string::npos &&
        neutralProfile.find("criminal.vanta=0:Neutral") != std::string::npos,
        "new commander receives neutral multi-organization standings");
  const auto initialEconomy = command(first, "ECONOMY", "ECONOMY END");
  check(initialEconomy.find("MARKET station=KEPLER station-id=0 system=KEPLER region=KEPLER_REACH owner=authority.kepler commodity=food sell-price=20 buy-price=16 stock=113") != std::string::npos &&
        initialEconomy.find("owner=authority.kepler commodity=parts sell-price=65 buy-price=52 stock=43") != std::string::npos &&
        initialEconomy.find("owner=corp.orion commodity=ore sell-price=0 buy-price=60 stock=0 demand=300 npc-buy-budget=18000") != std::string::npos &&
        initialEconomy.find("credits-transferred=595") != std::string::npos &&
        initialEconomy.find("npc-sell-volume=14 npc-sell-value=595") != std::string::npos &&
        initialEconomy.find("market-transactions=2") != std::string::npos &&
        initialEconomy.find("starter-grants=1500") != std::string::npos &&
        initialEconomy.find("ECONOMY END policy=PRODUCTION_LIKE") != std::string::npos,
        "regional production-like market and economic telemetry expose prior committed flows");
  const auto initialGalaxy = command(first, "GALAXY", "GALAXY END", 600);
  check(initialGalaxy.find("GALAXY BEGIN current=KEPLER known-space-systems=200") != std::string::npos &&
        initialGalaxy.find("TERRITORY faction=faction.commonwealth capital=CONCORDIA commerce-hub=VANTAGE") != std::string::npos &&
        initialGalaxy.find("TERRITORY faction=faction.aurelian capital=AURELIA commerce-hub=LUMEN") != std::string::npos &&
        initialGalaxy.find("SYSTEM id=KEPLER name=Kepler region=KEPLER_REACH domain=KNOWN_SPACE security=+0.6 class=HIGH sovereign-type=NPC_FACTION sovereign-id=faction.commonwealth") != std::string::npos &&
        initialGalaxy.find("economy=GATE_LOGISTICS infrastructure=STATION,WAREHOUSE,GATEWATCH,EXTRACTION,OUTPOST") != std::string::npos &&
        initialGalaxy.find("SYSTEM id=GLOAM name=Gloam region=KEPLER_REACH domain=KNOWN_SPACE security=-1.0 class=LOW sovereign-type=NPC_FACTION") != std::string::npos &&
        initialGalaxy.find("SYSTEM id=PATHFINDER_REACH name=Pathfinder_Reach region=OUTER_REACH domain=KNOWN_SPACE security=0.0 class=ZERO_SPACE sovereign-type=UNCLAIMED sovereign-id=none discovery=CHARTED roles=FRONTIER future-infrastructure=0") != std::string::npos &&
        initialGalaxy.find("SYSTEM id=LANTERN_ONE name=Lantern_One region=LANTERN_CORRIDOR domain=KNOWN_SPACE security=0.0 class=ZERO_SPACE") != std::string::npos &&
        initialGalaxy.find("SYSTEM id=DARKWARD") == std::string::npos &&
        initialGalaxy.find("SYSTEM id=RIFTWARD") == std::string::npos &&
        initialGalaxy.find("GATE id=TRUNK.KEPLER.FARPOINT from=KEPLER to=FARPOINT route=MAJOR_INTERFACTION_TRUNK permanent=1") != std::string::npos &&
        initialGalaxy.find("GATE id=GATE.KEPLER.GLOAM from=KEPLER to=GLOAM route=BACKWATER permanent=1") != std::string::npos &&
        initialGalaxy.find("BORDER gate=TRUNK.KEPLER.FARPOINT") != std::string::npos &&
        initialGalaxy.find("GALAXY END known-space-systems=200") != std::string::npos,
        "authoritative galaxy query exposes v0.20 profiles while omitting undiscovered physical truth");
  command(first, "SHIPYARD BUY TITAN_MULE", "ERR insufficient-credits");
  expectPersistenceFailure(first, "COMPANION ISSUE");
  const auto issuedCompanion = command(first, "COMPANION ISSUE", "OK COMPANION ISSUED");
  const std::string companionToken = responseField(issuedCompanion, "token=");
  const std::string companionTokenId = responseField(issuedCompanion, "id=");
  check(companionToken.rfind("hc1." + companionTokenId + ".", 0) == 0 &&
        responseField(issuedCompanion, "scope=") == "profile.read",
        "companion token issued once with profile-read scope");
  const auto companionList = command(first, "COMPANION LIST", "COMPANION END");
  check(companionList.find("COMPANION TOKEN id=" + companionTokenId) != std::string::npos &&
        companionList.find("scope=profile.read") != std::string::npos,
        "full player session lists active companion token metadata");
  command(first,"REPAIR","ERR hull-full");
  const auto missionOffer = command(first,"MISSION","MISSION 1 title=First Ore");
  check(missionOffer.find("issuer=corp.orion issuer-name=Orion_Extraction_Group") != std::string::npos &&
        missionOffer.find("jurisdiction=authority.kepler jurisdiction-name=Kepler_Authority") != std::string::npos,
        "First Ore identifies Orion issuer and Kepler jurisdiction");
  expectPersistenceFailure(first,"ACCEPT");
  check(command(first,"MISSION","MISSION 1 title=First Ore").find("title=First Ore") != std::string::npos,
        "failed mission acceptance rolls back stage");
  expectPersistenceFailure(first,"UPGRADE engine");
  const auto failedUpgradeProfile = command(first,"PROFILE","PROFILE");
  check(failedUpgradeProfile.find("credits=1500") != std::string::npos &&
        failedUpgradeProfile.find("engine-level=1") != std::string::npos,
        "failed engine upgrade rolls back profile");
  const auto acceptedMission = command(first,"ACCEPT","OK MISSION ACCEPTED");
  check(acceptedMission.find("issuer=corp.orion jurisdiction=authority.kepler") != std::string::npos,
        "accepted First Ore carries canonical ownership metadata");
  const auto missionGalnet = command(first,"GALNET","GALNET END");
  check(missionGalnet.find("id=orion-first-ore-available") != std::string::npos,
        "mission availability publishes one GalNet event");
  command(first,"TURNIN","ERR objective-incomplete");
  command(first,"BUY food 2","OK BOUGHT food quantity=2 total=40");
  const auto economyBeforeFailedTrade = command(first, "ECONOMY", "ECONOMY END");
  expectPersistenceFailure(first,"BUY parts 1");
  check(command(first,"PROFILE","PROFILE").find("credits=1460") != std::string::npos,
        "failed trade rolls back credits");
  const auto economyAfterFailedTrade = command(first, "ECONOMY", "ECONOMY END");
  check(economyBeforeFailedTrade.find("commodity=food sell-price=20 buy-price=16 stock=111 demand=80 npc-buy-budget=1280") != std::string::npos &&
        economyBeforeFailedTrade.find("commodity=parts sell-price=65 buy-price=52 stock=43 demand=80 npc-buy-budget=4160") != std::string::npos &&
        economyBeforeFailedTrade.find("credits-transferred=635") != std::string::npos &&
        economyBeforeFailedTrade.find("npc-sell-volume=16 npc-sell-value=635") != std::string::npos &&
        economyBeforeFailedTrade.find("market-transactions=3") != std::string::npos &&
        economyAfterFailedTrade.find("commodity=food sell-price=20 buy-price=16 stock=111 demand=80 npc-buy-budget=1280") != std::string::npos &&
        economyAfterFailedTrade.find("commodity=parts sell-price=65 buy-price=52 stock=43 demand=80 npc-buy-budget=4160") != std::string::npos &&
        economyAfterFailedTrade.find("credits-transferred=635") != std::string::npos &&
        economyAfterFailedTrade.find("npc-sell-volume=16 npc-sell-value=635") != std::string::npos &&
        economyAfterFailedTrade.find("market-transactions=3") != std::string::npos,
        "failed trade rolls back market state and economic telemetry");
  command(first,"SELL food 1","OK SOLD food quantity=1 total=16");
  check(command(first,"CONTACTS","CONTACTS END").find("CONTACT HAULER-7 hauler") != std::string::npos,
        "moving hauler contact stream");
  expectPersistenceFailure(first,"LAUNCH");
  check(flightState(first).docked,"failed launch rolls back docked state");
  command(first,"LAUNCH","OK LAUNCHED");
  command(first,"MINE","ERR asteroid-out-of-range");
  flyTo(first,0,220);
  expectPersistenceFailure(first,"MINE");
  check(flightState(first).cargo == 0,"failed mining rolls back cargo");
  check(command(first,"PROFILE","PROFILE").find("mission-ore-mined=0") != std::string::npos,
        "failed mining rolls back mission objective");
  command(first,"TURNIN","ERR objective-incomplete");
  command(first,"MINE","OK MINED cargo=1");
  check(flightState(first).cargo == 1,"successful mining updates authoritative cargo");
  check(command(first,"PROFILE","PROFILE").find("mission-ore-mined=1") != std::string::npos,
        "successful mining marks mission objective");
  command(first,"MINE","ERR mining-cooldown");
  command(first,"DOCK","ERR station-out-of-range");
  flyTo(first,0,35);
  const auto failedSale = expectPersistenceFailure(first,"DOCK");
  check(failedSale.find("TRANSACTION DOCK_SALE") == std::string::npos,
        "failed sale emits no transaction result");
  const auto recoveredFlight=flightState(first);
  check(!recoveredFlight.docked && recoveredFlight.cargo==1,"failed sale preserves cargo and flight");
  const auto docking = command(first,"DOCK","TRANSACTION DOCK_SALE");
  check(docking.find("OK DOCKED earned=0 ore-retained=1") != std::string::npos && flightState(first).cargo == 1,
        "docking retains ore and pays no currency or XP");
  const auto nextInventory = responseField(command(first,"INVENTORY LIST 0","INVENTORY END"), "next=");
  const auto sellRequest = "INVENTORY " + nextInventory + " SELL ore ALL";
  expectPersistenceFailure(first, sellRequest);
  check(flightState(first).cargo == 1, "failed explicit sale retains the ore");
  const auto sale = command(first, sellRequest, "INVENTORY END");
  check(sale.find("OK INVENTORY SELL resource=ore quantity=1 credits=60 experience=5") != std::string::npos,
        "explicit sale reports the authoritative unchanged price and XP");
  command(first, sellRequest, "INVENTORY END");
  check(command(first,"PROFILE","PROFILE").find("credits=1536 experience=5") != std::string::npos,
        "sale commits credits and experience");
  const auto committedEconomy = command(first, "ECONOMY", "ECONOMY END");
  check(committedEconomy.find("commodity=food sell-price=20 buy-price=16 stock=112 demand=79 npc-buy-budget=1264") != std::string::npos &&
        committedEconomy.find("commodity=parts sell-price=65 buy-price=52 stock=43 demand=80 npc-buy-budget=4160") != std::string::npos &&
        committedEconomy.find("commodity=ore sell-price=0 buy-price=60 stock=1 demand=299 npc-buy-budget=17940") != std::string::npos &&
        committedEconomy.find("credits-transferred=711") != std::string::npos &&
        committedEconomy.find("npc-buy-volume=2 npc-buy-value=76") != std::string::npos &&
        committedEconomy.find("npc-sell-volume=16 npc-sell-value=635") != std::string::npos &&
        committedEconomy.find("market-transactions=5") != std::string::npos &&
        committedEconomy.find("ore-mined=1") != std::string::npos,
        "commodity and ore transfers update the regional order book and economic telemetry atomically");
  check(flightState(first).docked,"docked live ship");
  const std::string chat = "CHAT Ready for launch\n";
  check(tlsSend(first, chat.data(), chat.size(), 0) == static_cast<ssize_t>(chat.size()), "send durable chat");
  check(receiveUntil(first, "CHAT user=explorer").find("text=Ready for launch") != std::string::npos,
        "chat saved successfully");
  const std::string shortPassword = "CREATE newcomer short New Pilot\n";
  check(tlsSend(first, shortPassword.data(), shortPassword.size(), 0) == static_cast<ssize_t>(shortPassword.size()), "send short password");
  check(receiveUntil(first, "ERR password-length").find("ERR password-length") != std::string::npos,
        "short new password rejected");
  const std::string invalidLogin = "LOGIN pilot wrong-password\n";
  for (int i = 0; i < 4; ++i) {
    check(tlsSend(first, invalidLogin.data(), invalidLogin.size(), 0) == static_cast<ssize_t>(invalidLogin.size()),
          "send invalid login");
    check(receiveUntil(first, "ERR invalid-login").find("ERR invalid-login") != std::string::npos,
          "invalid login rejected");
  }
  closeConnection(first);

  int replacement = -1;
  for (int i = 0; i < 40 && replacement < 0; ++i) {
    usleep(50000);
    replacement = connectTo(port);
    if (replacement >= 0 && receiveUntil(replacement, "INFO commands=").find("WELCOME Helion/2") == std::string::npos) {
      closeConnection(replacement);
      replacement = -1;
    }
  }
  check(replacement >= 0, "slot released after disconnect");
  check(tlsSend(replacement, login.data(), login.size(), 0) == static_cast<ssize_t>(login.size()),
        "reconnect legacy commander");
  check(receiveUntil(replacement, "OK LOGIN").find("OK LOGIN user=pilot") != std::string::npos,
        "reconnected commander authenticates");
  const auto restoredPilot = command(replacement,"PROFILE","PROFILE");
  check(restoredPilot.find("credits=1500") == std::string::npos &&
        restoredPilot.find("max-fuel=100") != std::string::npos &&
        restoredPilot.find(" fuel=") != std::string::npos &&
        restoredPilot.find("fitted-engine=engine-efficient") != std::string::npos &&
        restoredPilot.find("fitted-weapon=pulse-laser") != std::string::npos &&
        restoredPilot.find("salvage=1") != std::string::npos,
        "fuel loadout and combat reward survive reconnect");
  command(replacement,"RECOVER","ERR recovery-not-required");
  command(replacement,"LAUNCH","OK LAUNCHED");
  check(command(replacement,"CONTACTS","CONTACTS END").find("CONTACT RAIDER-2 hostile") != std::string::npos,
        "next launch creates a new deterministic combat encounter");
  command(replacement, "COMPANION AUTH " + companionToken, "OK COMPANION AUTH");
  check(command(replacement, "PROFILE", "PROFILE").find("user=explorer") != std::string::npos,
        "companion token grants profile-read access");
  command(replacement, "BUY food 1", "ERR scope-denied");
  command(replacement, "CHAT forbidden", "ERR scope-denied");
  command(replacement, "COMPANION ISSUE", "ERR scope-denied");
  command(replacement, "LOGIN explorer synthetic-password", "ERR scope-denied");
  command(replacement, "CREATE tokenescape synthetic-password Token Escape", "ERR scope-denied");
  closeConnection(replacement);

  kill(child, SIGTERM);
  int status = 0;
  check(waitpid(child, &status, 0) == child && WIFEXITED(status) && WEXITSTATUS(status) == 0, "server shuts down cleanly");
  childPid = -1;
  struct stat info{};
  check(stat(data.c_str(), &info) == 0 && (info.st_mode & 0777) == 0600, "data file owner-only");
  std::ifstream file(data);
  const std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
  check(content.find("H\tpilot\t$scrypt$") != std::string::npos &&
        content.find("H\twingman\t$scrypt$") != std::string::npos, "all legacy profiles migrated");
  check(content.rfind("E\tdevelopment\n", 0) == 0,
        "legacy persistence migrates to an explicit development environment");
  check(occurrences(content, "\nY\t") == 200,
        "legacy persistence gains one authoritative state record per canonical system");
  check(content.find("legacy-pass-one") == std::string::npos &&
        content.find("$legacy-pass-two") == std::string::npos, "plaintext removed from current data file");
  check(occurrences(content, "S\tpilot\t") == 1 && occurrences(content, "S\texplorer\t") == 1 &&
        occurrences(content, "S\twingman\t") == 2,
        "legacy migration is idempotent and purchased ownership persists exactly once");
  check(occurrences(content, "\tSIDEWINDER\tDriftjack\t") == 3,
        "new and imported starter defaults persist under the existing S-row schema");
  check(content.find("T\t" + companionTokenId + "\texplorer\t$sha256$") != std::string::npos,
        "companion token verifier persists with owner");
  check(content.find(companionToken) == std::string::npos, "plaintext companion bearer token is never persisted");

  check(stat((data + ".lock").c_str(), &info) == 0 && (info.st_mode & 0777) == 0600,
        "stable owner-only lock file remains after shutdown");
  bool strippedVariant = false;
  bool changedGalaxyState = false;
  std::size_t retainedLegacyGalaxyRecords = 0;
  std::size_t removedLegacyKnowledgeRecords = 0;
  {
    std::ifstream input(data);
    std::ostringstream rewritten;
    std::string line;
    while (std::getline(input, line)) {
      std::vector<std::string> fields;
      std::size_t start = 0;
      while (start <= line.size()) {
        const auto end = line.find('\t', start);
        fields.push_back(line.substr(start, end == std::string::npos ? std::string::npos : end - start));
        if (end == std::string::npos) break;
        start = end + 1;
      }
      if (fields.size() == 6 && fields[0] == "Y") {
        ++retainedLegacyGalaxyRecords;
        if (retainedLegacyGalaxyRecords > 90) continue;
      }
      if ((fields[0] == "V" && fields[1] == "GALAXY_KNOWLEDGE") || fields[0] == "Z") continue;
      if (fields.size() == 4 && fields[0] == "D") {
        ++removedLegacyKnowledgeRecords;
        continue;
      }
      if (fields.size() == 6 && fields[0] == "Y" && fields[1] == "DARKWARD") {
        fields[3] = "PLAYER_ALLIANCE";
        fields[4] = "alliance.frontier_coalition";
        fields[5] = "CHARTED";
        changedGalaxyState = true;
        line.clear();
        for (std::size_t i = 0; i < fields.size(); ++i) {
          if (i != 0) line.push_back('\t');
          line += fields[i];
        }
      } else if (fields.size() >= 23 && fields[0] == "H" && fields[1] == "explorer") {
        fields[21] = "50";
        fields[22] = "100";
        line.clear();
        for (std::size_t i = 0; i < fields.size(); ++i) {
          if (i != 0) line.push_back('\t');
          line += fields[i];
        }
      } else if (fields.size() == 33 && fields[0] == "S" && fields[1] == "explorer") {
        // An old custom name equal to the retired model label is ambiguous:
        // preserve it rather than guessing that it was a generated default.
        fields[4] = "Sidewinder";
        fields[15] = "50";
        line.clear();
        for (std::size_t i = 0; i < fields.size(); ++i) {
          if (i != 0) line.push_back('\t');
          line += fields[i];
        }
      } else if (fields.size() == 33 && fields[0] == "S" && fields[1] == "pilot") {
        // Exercise exact persisted bytes: spaces, literal percent, escaped backslash and UTF-8.
        fields[4] = "  Pilot%_\\\\route_\xCE\xA9  ";
        line.clear();
        for (std::size_t i = 0; i < fields.size(); ++i) {
          if (i != 0) line.push_back('\t');
          line += fields[i];
        }
      } else if (fields.size() == 33 && fields[0] == "S" && fields[1] == "wingman" &&
                 fields[3] == "TITAN_MULE") {
        // The initial Batch 13 S schema had no trailing visual variant.
        fields.pop_back();
        strippedVariant = true;
        line.clear();
        for (std::size_t i = 0; i < fields.size(); ++i) {
          if (i != 0) line.push_back('\t');
          line += fields[i];
        }
      }
      rewritten << line << '\n';
    }
    std::ofstream output(data, std::ios::trunc);
    output << rewritten.str();
  }
  check(strippedVariant && changedGalaxyState && retainedLegacyGalaxyRecords == 200 &&
        removedLegacyKnowledgeRecords == 600,
        "old owned-ship fixture valid Zero Space state and pre-knowledge 90-system migration fixture are present");
  // Restart over the retained lock inode and verify actual persisted data.
  childPid = fork();
  check(childPid >= 0, "fork restarted server");
  if (childPid == 0) {
    execl(argv[1], argv[1], portText.c_str(), data.c_str(), "--cert", argv[2], "--key", argv[3], static_cast<char*>(nullptr));
    _exit(127);
  }
  int restarted = -1;
  for (int i = 0; i < 80 && restarted < 0; ++i) {
    usleep(50000);
    restarted = connectTo(port);
  }
  check(restarted >= 0, "restart reacquires persistence lock");
  check(receiveUntil(restarted, "INFO commands=").find("WELCOME Helion/2") != std::string::npos,
        "restarted greeting");
  const std::string restoredLogin = "LOGIN explorer synthetic-password\n";
  check(tlsSend(restarted, restoredLogin.data(), restoredLogin.size(), 0) == static_cast<ssize_t>(restoredLogin.size()),
        "send restored login");
  check(receiveUntil(restarted, "OK LOGIN").find("OK LOGIN user=explorer display=Explorer One") != std::string::npos,
        "created account survives restart");
  const auto oldNamedFleet = command(restarted, "SHIPYARD LIST", "SHIPYARD END");
  check(oldNamedFleet.find("hull=SIDEWINDER name=Sidewinder") != std::string::npos &&
        oldNamedFleet.find("name=Driftjack") == std::string::npos,
        "old custom Sidewinder name survives reload without model-label substitution");
  check(command(restarted, "FLIGHT", "ACTIVE SHIP").find("display=Driftjack") != std::string::npos,
        "active hull presentation is independent of the saved custom name");
  const auto restoredFlight = flightState(restarted);
  check(restoredFlight.docked && restoredFlight.cargo == 0 && restoredFlight.hull == 50,
        "docked sold state survives reconnect");
  const auto restoredEconomy = command(restarted, "ECONOMY", "ECONOMY END");
  check(restoredEconomy.find("commodity=food sell-price=20 buy-price=16 stock=112 demand=79 npc-buy-budget=1264") != std::string::npos &&
        restoredEconomy.find("commodity=ore sell-price=0 buy-price=60 stock=1 demand=299 npc-buy-budget=17940") != std::string::npos &&
        restoredEconomy.find("credits-transferred=711") != std::string::npos &&
        restoredEconomy.find("npc-buy-volume=2 npc-buy-value=76") != std::string::npos &&
        restoredEconomy.find("npc-sell-volume=16 npc-sell-value=635") != std::string::npos &&
        restoredEconomy.find("market-transactions=5") != std::string::npos &&
        restoredEconomy.find("ore-mined=1") != std::string::npos,
        "regional market state and economic telemetry survive server restart deterministically");
  const auto restoredGalaxy = command(restarted, "GALAXY", "GALAXY END", 600);
  check(restoredGalaxy.find("GALAXY BEGIN current=KEPLER known-space-systems=200") != std::string::npos &&
        restoredGalaxy.find("SYSTEM id=DARKWARD name=Darkward region=OUTER_REACH domain=KNOWN_SPACE security=0.0 class=ZERO_SPACE sovereign-type=PLAYER_ALLIANCE sovereign-id=alliance.frontier_coalition discovery=CHARTED roles=FRONTIER future-infrastructure=1") != std::string::npos &&
        restoredGalaxy.find("GALAXY END known-space-systems=200") != std::string::npos,
        "security sovereignty discovery infrastructure eligibility and derived borders reload exactly");
  std::ifstream migratedGalaxyFile(data);
  const std::string migratedGalaxy((std::istreambuf_iterator<char>(migratedGalaxyFile)),
                                   std::istreambuf_iterator<char>());
  check(occurrences(migratedGalaxy, "\nY\t") == 200,
        "the retained 90-system save deterministically migrates once to the 200-system registry");
  check(occurrences(migratedGalaxy, "\nD\t") == 600,
        "legacy commanders receive complete deterministic per-commander knowledge records");
  const auto restoredWingmanLogin = command(restarted, "LOGIN wingman $legacy-pass-two", "OK LOGIN");
  check(restoredWingmanLogin.find("user=wingman") != std::string::npos,
        "older owned-ship variant schema loads after restart");
  const auto restoredWingmanProfile = command(restarted, "PROFILE", "PROFILE");
  check(restoredWingmanProfile.find("hull-id=TITAN_MULE") != std::string::npos &&
        restoredWingmanProfile.find("owned-ships=2") != std::string::npos &&
        restoredWingmanProfile.find("credits=46605") != std::string::npos,
        "purchased fleet, active ship and debit survive server restart exactly once");
  command(restarted, "LOGIN explorer synthetic-password", "OK LOGIN");
  const auto restoredTokens = command(restarted, "COMPANION LIST", "COMPANION END");
  check(restoredTokens.find("id=" + companionTokenId) != std::string::npos,
        "companion token metadata survives restart");
  expectPersistenceFailure(restarted, "COMPANION REVOKE " + companionTokenId);
  check(command(restarted, "COMPANION LIST", "COMPANION END").find("id=" + companionTokenId) != std::string::npos,
        "failed companion revocation rolls back");
  command(restarted, "COMPANION REVOKE " + companionTokenId, "OK COMPANION REVOKED");
  check(command(restarted, "COMPANION LIST", "COMPANION END").find("id=" + companionTokenId) == std::string::npos,
        "companion token removed after durable revocation");
  expectPersistenceFailure(restarted,"REPAIR");
  const auto failedRepairProfile = command(restarted,"PROFILE","PROFILE");
  check(failedRepairProfile.find("credits=1536") != std::string::npos &&
        failedRepairProfile.find("hull=50") != std::string::npos &&
        failedRepairProfile.find("mission-ore-mined=1") != std::string::npos,
        "failed hull repair rolls back profile");
  command(restarted,"REPAIR","OK REPAIRED hull=100 cost=150");
  const std::string queries = "PROFILE\nSTATE\n";
  check(tlsSend(restarted, queries.data(), queries.size(), 0) == static_cast<ssize_t>(queries.size()), "query restored state");
  const std::string restored = receiveUntil(restarted, "STATE profiles=3 messages=1");
  {
    std::ifstream persisted(data);
    const std::string exact((std::istreambuf_iterator<char>(persisted)), std::istreambuf_iterator<char>());
    check(exact.find("\tSIDEWINDER\tSidewinder\t") != std::string::npos &&
          exact.find("\tSIDEWINDER\t  Pilot%_\\\\route_\xCE\xA9  \t") != std::string::npos &&
          occurrences(exact, "\tSIDEWINDER\tDriftjack\t") == 1,
          "loaded custom names round-trip byte-for-byte through subsequent saves");
  }
  check(restored.find("ship=sidewinder") != std::string::npos &&
        restored.find("credits=1386 experience=5") != std::string::npos &&
        restored.find("STATE profiles=3 messages=1") != std::string::npos, "profile and chat survive restart");
  expectPersistenceFailure(restarted,"TURNIN");
  const auto failedTurninProfile = command(restarted,"PROFILE","PROFILE");
  check(failedTurninProfile.find("mission-stage=1") != std::string::npos &&
        failedTurninProfile.find("corp.orion=0:Neutral") != std::string::npos,
        "failed mission reward rolls back reputation and progression");
  command(restarted,"TURNIN","OK MISSION COMPLETE");
  check(command(restarted,"PROFILE","PROFILE").find("mission-stage=2 mission-ore-mined=0") != std::string::npos,
        "turnin clears objective after completion");
  const auto completedMissionGalnet = command(restarted,"GALNET","GALNET END");
  check(completedMissionGalnet.find("id=orion-first-ore-completed") != std::string::npos &&
        completedMissionGalnet.find("id=orion-first-ore-available") != std::string::npos,
        "mission completion publishes and retains GalNet history");
  command(restarted,"TURNIN","ERR mission-not-active");
  command(restarted,"LAUNCH","OK LAUNCHED");
  std::ifstream checkpointBeforeFile(data);
  const std::string checkpointBefore((std::istreambuf_iterator<char>(checkpointBeforeFile)), std::istreambuf_iterator<char>());
  command(restarted,"INPUT 1 0 0","FLIGHT");
  bool checkpointObserved = false;
  for (int i = 0; i < 150 && !checkpointObserved; ++i) {
    usleep(20000);
    std::ifstream checkpointAfterFile(data);
    const std::string checkpointAfter((std::istreambuf_iterator<char>(checkpointAfterFile)), std::istreambuf_iterator<char>());
    checkpointObserved = checkpointAfter != checkpointBefore;
  }
  check(checkpointObserved, "dirty flight state reaches periodic checkpoint");
  closeConnection(restarted);
  kill(childPid, SIGTERM);
  check(waitpid(childPid, &status, 0) == childPid && WIFEXITED(status) && WEXITSTATUS(status) == 0,
        "restarted server shuts down cleanly");
  childPid = -1;

  const int isolationPort = freePort();
  childPid = fork();
  check(childPid >= 0, "fork slow-client server");
  if (childPid == 0) {
    const std::string isolationPortText = std::to_string(isolationPort);
    execl(argv[1], argv[1], isolationPortText.c_str(), data.c_str(), "--max-clients", "4", "--cert", argv[2], "--key", argv[3], static_cast<char*>(nullptr));
    _exit(127);
  }
  int slow = -1;
  for (int i = 0; i < 80 && slow < 0; ++i) {
    usleep(50000);
    slow = connectTo(isolationPort);
  }
  check(slow >= 0, "slow-client server accepts first TLS client");
  check(receiveUntil(slow, "INFO commands=").find("WELCOME Helion/2") != std::string::npos, "slow-client greeting");
  command(slow, "COMPANION AUTH " + companionToken, "ERR invalid-companion-token");
  command(slow,"LOGIN explorer synthetic-password","OK LOGIN");
  command(slow,"TURNIN","ERR mission-not-active");
  int receiveBuffer = 1024;
  check(setsockopt(slow, SOL_SOCKET, SO_RCVBUF, &receiveBuffer, sizeof(receiveBuffer)) == 0,
        "constrain slow client receive buffer");
  int fast = -1;
  for (int i = 0; i < 80 && fast < 0; ++i) {
    usleep(50000);
    fast = connectTo(isolationPort);
  }
  check(fast >= 0, "slow-client server accepts second TLS client");
  check(receiveUntil(fast, "INFO commands=").find("WELCOME Helion/2") != std::string::npos, "fast-client greeting");
  command(fast,"LOGIN explorer synthetic-password","OK LOGIN");
  command(fast,"INPUT 1 0 0","FLIGHT");
  const auto baseline = flightState(fast);
  std::string flood;
  for (int i = 0; i < 160; ++i) flood += "CONTACTS\n";
  std::atomic<bool> floodStarted{false};
  std::thread slowFlood([&]() {
    floodStarted.store(true);
    (void)tlsSend(slow, flood.data(), flood.size(), 0);
  });
  for (int i = 0; i < 20 && !floodStarted.load(); ++i) usleep(10000);
  usleep(150000);
  const auto fastStart = std::chrono::steady_clock::now();
  const std::string stateRequest = "STATE\n";
  const auto stateSent = tlsSend(fast, stateRequest.data(), stateRequest.size(), 0);
  const auto stateResponse = receiveUntil(fast, "STATE profiles=3");
  const auto fastElapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
    std::chrono::steady_clock::now() - fastStart).count();
  const std::string flightRequest = "FLIGHT\n";
  const auto flightSent = tlsSend(fast, flightRequest.data(), flightRequest.size(), 0);
  const auto flightResponse = receiveUntil(fast, "FLIGHT ");
  helion::flight::State after;
  int afterCredits = 0, afterExperience = 0;
  const auto flightStart = flightResponse.find("FLIGHT ");
  const auto flightEnd = flightResponse.find('\n', flightStart);
  const bool parsedFlight = flightStart != std::string::npos && flightEnd != std::string::npos &&
    helion::flight::readSnapshot(flightResponse.substr(flightStart, flightEnd - flightStart), after, afterCredits, afterExperience);
  shutdown(slow, SHUT_RDWR);
  slowFlood.join();
  closeConnection(slow);
  closeConnection(fast);
  kill(childPid, SIGTERM);
  check(waitpid(childPid, &status, 0) == childPid && WIFEXITED(status) && WEXITSTATUS(status) == 0,
        "slow-client server shuts down cleanly");
  childPid = -1;
  check(stateSent == static_cast<ssize_t>(stateRequest.size()) &&
        stateResponse.find("STATE profiles=3") != std::string::npos && fastElapsed < 2000,
        "slow client does not block another client response");
  check(flightSent == static_cast<ssize_t>(flightRequest.size()) &&
        flightResponse.find("FLIGHT ") != std::string::npos &&
        parsedFlight && (std::abs(after.x - baseline.x) > 0.001 || std::abs(after.y - baseline.y) > 0.001 ||
          std::abs(after.vx - baseline.vx) > 0.001 || std::abs(after.vy - baseline.vy) > 0.001),
        "authoritative simulation remains available during slow client");

  {
    auto restockMarkets = helion::economy::seedMarkets(helion::economy::PricingPolicy::productionLike);
    auto* keplerOre = helion::economy::findOrder(restockMarkets, 0, "ore");
    check(keplerOre != nullptr, "find Kepler ore order for restock persistence test");
    keplerOre->stock = 1;
    keplerOre->demand = 299;
    keplerOre->buyBudget = 17940;
    const auto restockStep = helion::economy::restock(restockMarkets, helion::economy::PricingPolicy::productionLike);
    check(keplerOre->stock == 0 && restockStep.unitsAdded == 0 &&
          restockStep.demandAdded == 1 && restockStep.budgetAdded == 60,
          "restock normalizes above-target ore stock without negative unitsAdded");
    std::istringstream savedInput(content);
    std::ostringstream restockedSave;
    std::string line;
    bool updatedTelemetry = false;
    while (std::getline(savedInput, line)) {
      if (line.rfind("K\t", 0) == 0) {
        std::istringstream kInput(line);
        std::string kind, stationText, commodity;
        std::getline(kInput, kind, '\t');
        std::getline(kInput, stationText, '\t');
        std::getline(kInput, commodity, '\t');
        const auto* order = helion::economy::findOrder(restockMarkets, std::stoi(stationText), commodity);
        check(order != nullptr, "match persisted market row");
        restockedSave << "K\t" << order->station << '\t' << order->commodityId << '\t'
                      << order->stock << '\t' << order->demand << '\t' << order->buyBudget << '\n';
      } else if (line.rfind("T\t", 0) == 0 && occurrences(line, "\t") == 1) {
        auto parsedTelemetry = helion::economy::parseTelemetry(line.substr(2));
        check(parsedTelemetry.has_value(), "parse persisted economic telemetry");
        helion::economy::recordRestock(*parsedTelemetry, restockStep);
        check(parsedTelemetry->restockedUnits == 0 && helion::economy::validateTelemetry(*parsedTelemetry),
              "restock telemetry remains valid after above-target stock normalization");
        restockedSave << "T\t" << helion::economy::serializeTelemetry(*parsedTelemetry) << '\n';
        updatedTelemetry = true;
      } else {
        restockedSave << line << '\n';
      }
    }
    check(updatedTelemetry, "rewrote persisted economic telemetry after restock normalization");
    std::ofstream fixture(data, std::ios::trunc);
    fixture << restockedSave.str();
  }
  childPid = fork();
  check(childPid >= 0, "fork restock-reload server");
  if (childPid == 0) {
    execl(argv[1], argv[1], portText.c_str(), data.c_str(), "--cert", argv[2], "--key", argv[3], static_cast<char*>(nullptr));
    _exit(127);
  }
  int restockReloadClient = -1;
  for (int i = 0; i < 80 && restockReloadClient < 0; ++i) {
    usleep(50000);
    restockReloadClient = connectTo(port);
  }
  check(restockReloadClient >= 0, "server restarts cleanly after above-target restock normalization");
  check(receiveUntil(restockReloadClient, "INFO commands=").find("WELCOME Helion/2") != std::string::npos,
        "restock-reload server greeting");
  command(restockReloadClient, "LOGIN explorer synthetic-password", "OK LOGIN");
  const auto restockReloadEconomy = command(restockReloadClient, "ECONOMY", "ECONOMY END");
  check(restockReloadEconomy.find("commodity=ore sell-price=0 buy-price=60 stock=0 demand=300 npc-buy-budget=18000") != std::string::npos &&
        restockReloadEconomy.find("restocked-units=0 restocked-demand=1 restocked-npc-budget=60") != std::string::npos,
        "restarted server reloads normalized ore stock and non-negative restock telemetry");
  closeConnection(restockReloadClient);
  kill(childPid, SIGTERM);
  check(waitpid(childPid, &status, 0) == childPid && WIFEXITED(status) && WEXITSTATUS(status) == 0,
        "restock-reload server shuts down cleanly");
  childPid = -1;

  const std::string malformed = "P\tpilot\tlegacy-pass-one\tPilot\tfree-traders\tsidewinder\tbad-credits\t0\n";
  {
    std::ofstream fixture(data, std::ios::trunc);
    fixture << malformed;
  }
  const pid_t rejected = fork();
  check(rejected >= 0, "fork malformed-file server");
  if (rejected == 0) {
    execl(argv[1], argv[1], portText.c_str(), data.c_str(), "--cert", argv[2], "--key", argv[3], static_cast<char*>(nullptr));
    _exit(127);
  }
  childPid = rejected;
  check(waitpid(rejected, &status, 0) == rejected && WIFEXITED(status) && WEXITSTATUS(status) != 0,
        "malformed legacy file blocks startup");
  childPid = -1;
  std::ifstream preserved(data);
  const std::string afterFailure((std::istreambuf_iterator<char>(preserved)), std::istreambuf_iterator<char>());
  check(afterFailure == malformed, "failed migration preserves source file");
  std::string trailingObjective = content;
  const auto explorerRecord = trailingObjective.find("H\texplorer\t");
  const auto explorerEnd = trailingObjective.find('\n', explorerRecord);
  check(explorerRecord != std::string::npos && explorerEnd != std::string::npos, "find persisted explorer record");
  trailingObjective.insert(explorerEnd, "\textra");
  {
    std::ofstream fixture(data, std::ios::trunc);
    fixture << trailingObjective;
  }
  const pid_t trailingRejected = fork();
  check(trailingRejected >= 0, "fork trailing-field server");
  if (trailingRejected == 0) {
    execl(argv[1], argv[1], portText.c_str(), data.c_str(), "--cert", argv[2], "--key", argv[3], static_cast<char*>(nullptr));
    _exit(127);
  }
  childPid = trailingRejected;
  check(waitpid(trailingRejected, &status, 0) == trailingRejected && WIFEXITED(status) && WEXITSTATUS(status) != 0,
        "unexpected persistence fields block startup");
  childPid = -1;
  std::ifstream trailingPreserved(data);
  const std::string afterTrailingFailure((std::istreambuf_iterator<char>(trailingPreserved)), std::istreambuf_iterator<char>());
  check(afterTrailingFailure == trailingObjective, "trailing-field failure preserves source file");
  std::string oldFormat = content;
  const auto oldRecord = oldFormat.find("H\texplorer\t");
  const auto oldEnd = oldFormat.find('\n', oldRecord);
  const auto fieldTab = [](const std::string& source, std::size_t record, std::size_t field) {
    auto position = record;
    for (std::size_t index = 0; index < field; ++index) {
      position = source.find('\t', position + 1);
      if (position == std::string::npos) return position;
    }
    return position;
  };
  const auto oldObjectiveField = fieldTab(oldFormat, oldRecord, 23);
  check(oldRecord != std::string::npos && oldEnd != std::string::npos &&
        oldObjectiveField != std::string::npos && oldObjectiveField > oldRecord,
        "find old-format mission objective field");
  oldFormat.erase(oldObjectiveField, oldEnd - oldObjectiveField);
  {
    std::ofstream fixture(data, std::ios::trunc);
    fixture << oldFormat;
  }
  const pid_t oldFormatServer = fork();
  check(oldFormatServer >= 0, "fork old-format server");
  if (oldFormatServer == 0) {
    execl(argv[1], argv[1], portText.c_str(), data.c_str(), "--cert", argv[2], "--key", argv[3], static_cast<char*>(nullptr));
    _exit(127);
  }
  childPid = oldFormatServer;
  int oldFormatConnection = -1;
  for (int i = 0; i < 80 && oldFormatConnection < 0; ++i) {
    usleep(50000);
    oldFormatConnection = connectTo(port);
  }
  check(oldFormatConnection >= 0, "old-format persistence starts server");
  check(receiveUntil(oldFormatConnection, "INFO commands=").find("WELCOME Helion/2") != std::string::npos,
        "old-format persistence greeting");
  command(oldFormatConnection,"LOGIN explorer synthetic-password","OK LOGIN");
  check(command(oldFormatConnection,"PROFILE","PROFILE").find("mission-ore-mined=0") != std::string::npos,
        "old-format mission objective defaults false");
  closeConnection(oldFormatConnection);
  kill(childPid, SIGTERM);
  check(waitpid(childPid, &status, 0) == childPid && WIFEXITED(status) && WEXITSTATUS(status) == 0,
        "old-format server shuts down cleanly");
  childPid = -1;
  std::string invalidObjective = content;
  const auto invalidRecord = invalidObjective.find("H\texplorer\t");
  const auto invalidEnd = invalidObjective.find('\n', invalidRecord);
  const auto objectiveField = fieldTab(invalidObjective, invalidRecord, 23);
  check(invalidRecord != std::string::npos && invalidEnd != std::string::npos &&
        objectiveField != std::string::npos && objectiveField > invalidRecord,
        "find mission objective field");
  invalidObjective.replace(objectiveField + 1, invalidEnd - objectiveField - 1, "2");
  {
    std::ofstream fixture(data, std::ios::trunc);
    fixture << invalidObjective;
  }
  const pid_t invalidObjectiveRejected = fork();
  check(invalidObjectiveRejected >= 0, "fork invalid-objective server");
  if (invalidObjectiveRejected == 0) {
    execl(argv[1], argv[1], portText.c_str(), data.c_str(), "--cert", argv[2], "--key", argv[3], static_cast<char*>(nullptr));
    _exit(127);
  }
  childPid = invalidObjectiveRejected;
  check(waitpid(invalidObjectiveRejected, &status, 0) == invalidObjectiveRejected && WIFEXITED(status) && WEXITSTATUS(status) != 0,
        "invalid mission objective blocks startup");
  childPid = -1;
  std::ifstream invalidObjectivePreserved(data);
  const std::string afterInvalidObjectiveFailure((std::istreambuf_iterator<char>(invalidObjectivePreserved)),
                                                  std::istreambuf_iterator<char>());
  check(afterInvalidObjectiveFailure == invalidObjective, "invalid objective failure preserves source file");
  std::string partialKnowledge = content;
  const auto knowledgeRecord = partialKnowledge.find("\nD\t");
  const auto knowledgeEnd = partialKnowledge.find('\n', knowledgeRecord + 1);
  check(knowledgeRecord != std::string::npos && knowledgeEnd != std::string::npos,
        "find persisted commander knowledge record");
  partialKnowledge.erase(knowledgeRecord + 1, knowledgeEnd - knowledgeRecord);
  {
    std::ofstream fixture(data, std::ios::trunc);
    fixture << partialKnowledge;
  }
  const pid_t partialKnowledgeRejected = fork();
  check(partialKnowledgeRejected >= 0, "fork partial-knowledge server");
  if (partialKnowledgeRejected == 0) {
    execl(argv[1], argv[1], portText.c_str(), data.c_str(), "--cert", argv[2], "--key", argv[3], static_cast<char*>(nullptr));
    _exit(127);
  }
  childPid = partialKnowledgeRejected;
  check(waitpid(partialKnowledgeRejected, &status, 0) == partialKnowledgeRejected &&
        WIFEXITED(status) && WEXITSTATUS(status) != 0,
        "partial commander galaxy knowledge blocks startup");
  childPid = -1;
  std::ifstream partialKnowledgePreserved(data);
  const std::string afterPartialKnowledgeFailure((std::istreambuf_iterator<char>(partialKnowledgePreserved)),
                                                  std::istreambuf_iterator<char>());
  check(afterPartialKnowledgeFailure == partialKnowledge,
        "partial commander knowledge failure preserves the source save");
  std::string missingCommanderKnowledge;
  {
    std::istringstream input(content);
    std::string line;
    while (std::getline(input, line)) {
      if (line.rfind("D\twingman\t", 0) == 0) continue;
      missingCommanderKnowledge += line + '\n';
    }
  }
  check(occurrences(missingCommanderKnowledge, "\nD\twingman\t") == 0 &&
        occurrences(missingCommanderKnowledge, "\nD\t") != 0,
        "construct current-format save with one commander's entire knowledge block missing");
  {
    std::ofstream fixture(data, std::ios::trunc);
    fixture << missingCommanderKnowledge;
  }
  const pid_t missingCommanderKnowledgeRejected = fork();
  check(missingCommanderKnowledgeRejected >= 0, "fork missing-commander-knowledge server");
  if (missingCommanderKnowledgeRejected == 0) {
    execl(argv[1], argv[1], portText.c_str(), data.c_str(), "--cert", argv[2], "--key", argv[3], static_cast<char*>(nullptr));
    _exit(127);
  }
  childPid = missingCommanderKnowledgeRejected;
  check(waitpid(missingCommanderKnowledgeRejected, &status, 0) == missingCommanderKnowledgeRejected &&
        WIFEXITED(status) && WEXITSTATUS(status) != 0,
        "missing commander galaxy knowledge block blocks startup");
  childPid = -1;
  std::ifstream missingCommanderKnowledgePreserved(data);
  const std::string afterMissingCommanderKnowledgeFailure(
    (std::istreambuf_iterator<char>(missingCommanderKnowledgePreserved)),
    std::istreambuf_iterator<char>());
  check(afterMissingCommanderKnowledgeFailure == missingCommanderKnowledge,
        "missing commander knowledge failure preserves the source save");
  cleanup();
  std::cout << "server integration tests passed\n";
  return 0;
}
