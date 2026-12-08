#include "shared/industry.h"
#include "shared/inventory.h"
#include <cassert>
#include <functional>
#include <iostream>
#include <sstream>
using namespace helion;
namespace {
void rejects(const std::function<void()>& f) { bool bad=false; try { f(); } catch (const std::exception&) { bad=true; } assert(bad); }
}
int main() {
  // Independent expansion of the owner's six recipes; expected values are not
  // derived from the implementation's final assembly input vector.
  industry::Counts totals{};
  for (const auto& p : {std::pair{"casing",2}, {"optical-assembly",1}, {"capacitor",2},
       {"control-circuitry",1}, {"thermal-exchanger",1}, {"conductive-assembly",2}}) {
    const auto& r=industry::recipe(p.first);
    for (std::size_t n=0;n<totals.size();++n) totals[n]+=r.inputs[n]*p.second;
  }
  assert(totals[industry::itemIndex("structural-alloy")]==8);
  assert(totals[industry::itemIndex("conductive-metal")]==11);
  assert(totals[industry::itemIndex("optical-glass")]==2);
  assert(totals[industry::itemIndex("ceramic-insulation")]==2);
  assert(totals[industry::itemIndex("silicon-substrate")]==1);
  assert(industry::units(totals)==24);
  std::vector<ships::OwnedShip> fleet{ships::makeStarterShip("alice")};
  inventory::State inv; std::vector<inventory::Relocation> moves;
  inventory::importLegacy(inv,"alice",fleet,moves); int credits=1500;
  const auto bp=industry::buyBlueprint(inv,credits,"alice",false);
  assert(credits==1450 && inv.industry.blueprints.size()==1);
  inv.industry.stations["KEPLER"]={};
  auto& stock=inv.industry.stations["KEPLER"];
  stock[industry::itemIndex("ferrous-ore")]=2;
  stock[industry::itemIndex("copper-ore")]=3;
  stock[industry::itemIndex("silicate-ore")]=3;
  auto run=[&](const char* id, const std::string& blueprint="") {
    auto job=industry::enqueue(inv,credits,"alice",id,blueprint);
    assert(industry::advance(inv,industry::recipe(id).durationMs));
    industry::claim(inv,"alice",job);
    rejects([&]{industry::claim(inv,"alice",job);});
    inventory::validate(inv,"alice",fleet);
    return job;
  };
  for(int n=0;n<2;++n)run("refine-alloy");
  for(int n=0;n<3;++n)run("refine-conductive");
  run("refine-glass");run("refine-ceramic");run("refine-silicon");
  for(int n=0;n<2;++n)run("casing");
  run("optical-assembly");
  for(int n=0;n<2;++n)run("capacitor");
  run("control-circuitry");run("thermal-exchanger");
  for(int n=0;n<2;++n)run("conductive-assembly");
  const auto laser=run("pulse-laser",bp);
  assert(credits==1393); // 1500 -50copy -8refining -9components -40assembly.
  assert(inv.equipment.size()==4);
  assert(stock[industry::itemIndex("conductive-metal")]==1);
  assert(stock[industry::itemIndex("optical-glass")]==2);
  assert(stock[industry::itemIndex("ceramic-insulation")]==2);
  assert(stock[industry::itemIndex("silicon-substrate")]==3);
  assert(industry::units(stock)==8);
  assert(inv.industry.blueprints.empty()); // exhausted single-run copy archived.
  rejects([&]{industry::enqueue(inv,credits,"alice","pulse-laser",bp);});
  auto id=inv.equipment.back().id;assert(inv.equipment.back().definition=="pulse-laser");
  inventory::fit(inv,fleet,fleet[0].instanceId,id,"hardpoint.1");
  inventory::validate(inv,"alice",fleet);
  std::cout<<"PASS owner recipe expansion, exact 8raw/107GSC route, single-use copy, surplus and fitting\n";
  // Originals are locked only while productive; copy outputs reserve capacity
  // and survive cancellation/retries without granting another run.
  auto fresh=[&] {inventory::State s;std::vector<inventory::Relocation> m;inventory::importLegacy(s,"alice",fleet,m);return s;};
  auto funded=fresh();int money=20000;
  auto original=industry::buyBlueprint(funded,money,"alice",true);
  auto copyJob=industry::enqueue(funded,money,"alice","copy-pulse-laser",original);
  assert(money==4950 && funded.industry.currencySunk==15050);
  rejects([&]{industry::enqueue(funded,money,"alice","copy-pulse-laser",original);});
  industry::advance(funded,59999);assert(funded.industry.jobs.back().phase=="active");
  industry::advance(funded,1);
  auto unlocked=industry::enqueue(funded,money,"alice","copy-pulse-laser",original);
  industry::claim(funded,"alice",copyJob);industry::cancel(funded,money,unlocked);
  assert(funded.industry.blueprints.size()==2 && funded.industry.blueprints[0].original);
  auto copied=funded.industry.blueprints[1].id;
  assert(funded.industry.blueprints[1].origin==original && funded.industry.blueprints[1].runs==1);
  rejects([&]{industry::enqueue(funded,money,"alice","copy-pulse-laser",copied);});
  // Exactly one active and one queued. Queue refund, active loss, all locks released.
  auto active=industry::enqueue(funded,money,"alice","copy-pulse-laser",original);
  funded.industry.stations["KEPLER"][0]=2;
  auto queued=industry::enqueue(funded,money,"alice","refine-alloy");
  const auto queuedMoney=money;
  rejects([&]{industry::enqueue(funded,money,"alice","refine-alloy");});
  industry::cancel(funded,money,queued);assert(money==queuedMoney+1 && funded.industry.stations["KEPLER"][0]==2);
  rejects([&]{industry::cancel(funded,money,queued);});
  const auto activeMoney=money;
  industry::cancel(funded,money,active);assert(money==activeMoney);
  auto again=industry::enqueue(funded,money,"alice","copy-pulse-laser",original);
  industry::advance(funded,60000);industry::claim(funded,"alice",again);
  assert(funded.industry.blueprints[0].id==original && funded.industry.blueprints[0].runs==0);
  // A queued operation gets only time left after the active operation ends.
  auto queue=fresh();int budget=1500;queue.industry.stations["KEPLER"][0]=3;
  auto first=industry::enqueue(queue,budget,"alice","refine-alloy");
  auto second=industry::enqueue(queue,budget,"alice","refine-alloy");
  industry::advance(queue,9999);assert(queue.industry.jobs[1].remainingMs==10000);
  industry::advance(queue,1001);assert(queue.industry.jobs[0].phase=="ready" && queue.industry.jobs[1].remainingMs==9000);
  industry::cancel(queue,budget,second);assert(queue.industry.jobs[1].phase=="cancelled");
  rejects([&]{industry::cancel(queue,budget,first);});
  industry::claim(queue,"alice",first);inventory::validate(queue,"alice",fleet);
  // Output reservation blocks unrelated purchases and transfers. Rejection is
  // on a candidate, matching the server's transactional wrapper.
  auto full=fresh();full.industry.stations["KEPLER"][0]=1;full.stations["KEPLER"][0]=9997;
  auto fullBefore=full;int fullCash=1500;
  rejects([&]{auto candidate=full;auto cash=fullCash;industry::enqueue(candidate,cash,"alice","refine-alloy");});
  assert(full.industry.jobs.empty() && full.industry.stations==fullBefore.industry.stations);
  full.stations["KEPLER"][0]=9996;
  industry::enqueue(full,fullCash,"alice","refine-alloy");assert(inventory::stationUsed(full,"KEPLER")==10000);
  industry::advance(full,10000);industry::claim(full,"alice",full.industry.jobs[0].id);
  assert(inventory::stationUsed(full,"KEPLER")==10000);
  // A queued laser reserves its nine-unit refund even though output is one.
  // Filling every remaining station unit must still permit a lossless refund.
  auto refundable=fresh();int refundableCash=20000;
  auto reusable=industry::buyBlueprint(refundable,refundableCash,"alice",true);
  refundable.industry.stations["KEPLER"]=industry::recipe("pulse-laser").inputs;
  refundable.industry.stations["KEPLER"][0]=1;
  industry::enqueue(refundable,refundableCash,"alice","refine-alloy");
  auto reserved=industry::enqueue(refundable,refundableCash,"alice","pulse-laser",reusable);
  refundable.stations["KEPLER"][0]=inventory::kStationCapacity-inventory::stationUsed(refundable,"KEPLER");
  const auto heldMoney=refundableCash;industry::cancel(refundable,refundableCash,reserved);
  assert(refundableCash==heldMoney+40 && inventory::stationUsed(refundable,"KEPLER")==inventory::kStationCapacity);
  for(std::size_t n=0;n<industry::kItemCount;++n)assert(refundable.industry.stations["KEPLER"][n]==industry::recipe("pulse-laser").inputs[n]);
  inventory::validate(refundable,"alice",fleet);
  // Individually identified equipment limit counts undelivered outputs too.
  auto modules=fresh();int modulesCash=20000;auto b=industry::buyBlueprint(modules,modulesCash,"alice",true);
  for(const auto& r:industry::recipes())if(std::string(r.id)=="pulse-laser")modules.industry.stations["KEPLER"]=r.inputs;
  while(modules.equipment.size()<inventory::kEquipmentLimit-1) {
    auto equipment=inventory::allocate(modules,"alice");modules.equipment.push_back({equipment,"pulse-laser","station","","KEPLER",""});
  }
  auto produced=industry::enqueue(modules,modulesCash,"alice","pulse-laser",b);
  rejects([&]{inventory::allocate(modules,"alice");});
  industry::advance(modules,720000);industry::claim(modules,"alice",produced);
  assert(modules.equipment.size()==inventory::kEquipmentLimit);inventory::validate(modules,"alice",fleet);
  // Strict ledger round trip and corruption rejection.
  std::ostringstream serialized;industry::write(serialized,"alice",funded.industry);
  industry::State loaded;industry::LoadCounts counts;
  std::istringstream lines(serialized.str());std::string line;
  while(std::getline(lines,line)){std::vector<std::string> f;std::istringstream split(line);std::string token;while(std::getline(split,token,'\t'))f.push_back(token);industry::read(loaded,counts,f);}
  industry::finishRead(loaded,counts);auto round=funded;round.industry=loaded;inventory::validate(round,"alice",fleet);
  auto invalid=round;invalid.industry.jobs[0].revision=2;rejects([&]{inventory::validate(invalid,"alice",fleet);});
  invalid=round;invalid.industry.jobs[0].remainingMs=-1;rejects([&]{inventory::validate(invalid,"alice",fleet);});
  invalid=round;invalid.industry.blueprints[0].id="bp-626f62-1";rejects([&]{inventory::validate(invalid,"alice",fleet);});
  rejects([&]{industry::advance(round,-1);});
  auto mining=fresh();auto miningFleet=fleet;
  miningFleet[0].flight.docked=false;miningFleet[0].flight.x=-240;miningFleet[0].flight.y=-160;
  miningFleet[0].flight.vx=miningFleet[0].flight.vy=miningFleet[0].flight.cooldown=0;
  industry::extract(mining,miningFleet,miningFleet[0].instanceId,"ferrous-ore",1.0);
  assert(miningFleet[0].flight.cooldown==1.25);
  rejects([&]{industry::extract(mining,miningFleet,miningFleet[0].instanceId,"ferrous-ore",1.0);});
  miningFleet[0].flight.cooldown=0;
  industry::extract(mining,miningFleet,miningFleet[0].instanceId,"ferrous-ore",.65);
  assert(miningFleet[0].flight.cooldown==1.25*.65 && miningFleet[0].flight.cargo==0);
  std::cout<<"PASS original/copy reuse, locks, cancellation, queue timing, capacity, identity limits and strict ledger\n";

}
