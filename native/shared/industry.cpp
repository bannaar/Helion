#include "shared/industry.h"
#include "shared/inventory.h"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>

namespace helion::industry {
State::State() = default;
State::~State() = default;
State::State(const State&) = default;
State& State::operator=(const State&) = default;
State::State(State&&) = default;
State& State::operator=(State&&) = default;
namespace {
void require(bool ok, const std::string& why) { if (!ok) throw std::runtime_error(why); }
const std::array<Item,kItemCount> catalogue{{
  {"ferrous-ore","Ferrous ore"},{"copper-ore","Copper ore"},{"silicate-ore","Silicate ore"},
  {"structural-alloy","Structural alloy"},{"conductive-metal","Conductive metal"},
  {"optical-glass","Optical glass"},{"ceramic-insulation","Ceramic insulation"},{"silicon-substrate","Silicon substrate"},
  {"casing","Structural Alloy Casing"},{"optical-assembly","Optical Assembly"},
  {"capacitor","Energy Capacitor"},{"control-circuitry","Control Circuitry"},
  {"thermal-exchanger","Thermal Exchanger"},{"conductive-assembly","Conductive Metal Assembly"}
}};
Counts counts(std::initializer_list<std::pair<int,int>> values) {
  Counts c{}; for (auto [n,q]:values) c.at(static_cast<std::size_t>(n))=q; return c;
}
std::string prefix(std::string_view kind,std::string_view owner) {
  std::string p(kind); constexpr char hex[]="0123456789abcdef";
  for(unsigned char c:owner){p+=hex[c>>4];p+=hex[c&15];} return p+'-';
}
std::uint64_t number(std::string_view s) {
  std::uint64_t n=0;auto r=std::from_chars(s.data(),s.data()+s.size(),n);
  require(!s.empty()&&r.ec==std::errc{}&&r.ptr==s.data()+s.size()&&std::to_string(n)==s,"invalid-industry-integer");return n;
}
void identity(std::string_view id,std::string_view kind,std::string_view owner,std::uint64_t next) {
  require(id.size()<128,"industry-identity-too-long");
  auto p=prefix(kind,owner);require(id.substr(0,p.size())==p,"foreign-industry-identity");
  auto n=number(id.substr(p.size()));require(n>0&&n<next,"invalid-industry-identity");
}
std::string allocate(std::uint64_t& counter,std::string_view kind,std::string_view owner) {
  require(counter>0&&counter<std::numeric_limits<std::uint64_t>::max(),"industry-identity-exhausted");
  return prefix(kind,owner)+std::to_string(counter++);
}
Blueprint& blueprint(State& s,std::string_view id) {
  auto i=std::find_if(s.blueprints.begin(),s.blueprints.end(),[&](const auto& b){return b.id==id;});
  require(i!=s.blueprints.end(),"blueprint-not-owned");return *i;
}
Job& job(State& s,std::string_view id) {
  auto i=std::find_if(s.jobs.begin(),s.jobs.end(),[&](const auto& j){return j.id==id;});
  require(i!=s.jobs.end(),"job-not-owned");return *i;
}
bool reserving(const Job& j){return j.phase=="queued"||j.phase=="active"||j.phase=="ready";}
bool locking(const Job& j){return j.phase=="queued"||j.phase=="active"||(j.recipe=="research-pulse-laser"&&j.phase=="ready");}
int outputUnits(const Recipe& r){return r.product==Recipe::Product::materials?units(r.outputs):r.product==Recipe::Product::research?0:1;}
void capacity(const inventory::State& s) {
  require(inventory::stationUsed(s,"KEPLER")<=inventory::kStationCapacity,"station-full");
  require(s.equipment.size()+static_cast<std::size_t>(equipmentReservations(s.industry))<=inventory::kEquipmentLimit,"equipment-limit");
  std::size_t blueprints=s.industry.blueprints.size();
  for(const auto& j:s.industry.jobs)if(reserving(j)&&recipe(j.recipe,j.revision).product==Recipe::Product::copy)++blueprints;
  require(blueprints<=kBlueprintLimit,"blueprint-limit");
}
void sink(State& s,int fee){require(fee>=0&&s.currencySunk<=std::numeric_limits<std::uint64_t>::max()-static_cast<unsigned>(fee),"industry-currency-overflow");s.currencySunk+=static_cast<unsigned>(fee);}
void releaseExhausted(State& s) {
  s.blueprints.erase(std::remove_if(s.blueprints.begin(),s.blueprints.end(),[&](const auto& b){
    return !b.original&&b.runs==0&&std::none_of(s.jobs.begin(),s.jobs.end(),[&](const auto& j){return locking(j)&&j.blueprint==b.id;});
  }),s.blueprints.end());
}
bool start(State& s) {
  if(std::any_of(s.jobs.begin(),s.jobs.end(),[](const auto& j){return j.phase=="active";}))return false;
  auto i=std::find_if(s.jobs.begin(),s.jobs.end(),[](const auto& j){return j.phase=="queued";});if(i==s.jobs.end())return false;
  const auto& r=recipe(i->recipe,i->revision);
  if(r.product!=Recipe::Product::materials){auto& b=blueprint(s,i->blueprint);if(!b.original){require(b.runs==1,"blueprint-exhausted");--b.runs;}}
  sink(s,i->fee);i->started=true;i->phase="active";return true;
}
void prune(State& s) {
  while(s.jobs.size()>=kJobLimit){auto i=std::find_if(s.jobs.begin(),s.jobs.end(),[](const auto& j){return j.phase=="claimed"||j.phase=="cancelled";});require(i!=s.jobs.end(),"job-history-full-claim-ready-work");s.jobs.erase(i);}
}
}
const std::array<Item,kItemCount>& items(){return catalogue;}
const std::array<Vein,3>& veins(){ static const std::array<Vein,3> v{{{"ferrous-ore",-240,-160},{"copper-ore",-280,-80},{"silicate-ore",-280,0}}};return v; }
int itemIndex(std::string_view id){for(std::size_t n=0;n<catalogue.size();++n)if(id==catalogue[n].id)return static_cast<int>(n);return -1;}
const std::vector<Recipe>& recipes(){
  // Revision1 is immutable. A later balance change must add a revision, never
  // reinterpret the quantities, fees or duration referenced by an existing job.
  static const std::vector<Recipe> data{
    {"refine-alloy",1,counts({{0,1}}),counts({{3,4}}),1,10000},
    {"refine-conductive",1,counts({{1,1}}),counts({{4,4}}),1,10000},
    {"refine-glass",1,counts({{2,1}}),counts({{5,4}}),1,10000},
    {"refine-ceramic",1,counts({{2,1}}),counts({{6,4}}),1,10000},
    {"refine-silicon",1,counts({{2,1}}),counts({{7,4}}),1,10000},
    {"casing",1,counts({{3,3}}),counts({{8,1}}),1,10000},
    {"optical-assembly",1,counts({{5,2},{3,1}}),counts({{9,1}}),1,10000},
    {"capacitor",1,counts({{4,2},{6,1}}),counts({{10,1}}),1,10000},
    {"control-circuitry",1,counts({{7,1},{4,1}}),counts({{11,1}}),1,10000},
    {"thermal-exchanger",1,counts({{4,2},{3,1}}),counts({{12,1}}),1,10000},
    {"conductive-assembly",1,counts({{4,2}}),counts({{13,1}}),1,10000},
    {"pulse-laser",1,counts({{8,2},{9,1},{10,2},{11,1},{12,1},{13,2}}),{},40,720000,Recipe::Product::laser},
    {"copy-pulse-laser",1,{},{},50,60000,Recipe::Product::copy}
  };return data;
}
const Recipe& recipe(std::string_view id,int revision){
  static const Recipe research{"research-pulse-laser",1,{},{},0,0,Recipe::Product::research};
  if(id==research.id&&revision==1)return research;
  for(const auto& r:recipes())if(id==r.id&&revision==r.revision)return r;
  throw std::runtime_error("unknown-recipe-revision");
}
int researchFee(int level){require(level>=1&&level<=kMaxResearchLevel,"invalid-research-level");return 250*(1<<(level-1));}
std::int64_t researchDurationMs(int level){require(level>=1&&level<=kMaxResearchLevel,"invalid-research-level");return 600000LL*(1<<(level-1));}
std::int64_t assemblyDurationMs(std::int64_t base,int level){
  require(base>0&&level>=0&&level<=kMaxResearchLevel,"invalid-research-duration");
  // Ceiling division in basis points, with the remainder handled separately:
  // no intermediate multiplication of a potentially huge millisecond value.
  const std::int64_t factor=10000-500*level, quotient=base/10000, remainder=base%10000;
  require(quotient<=std::numeric_limits<std::int64_t>::max()/factor,"research-duration-overflow");
  const auto whole=quotient*factor, fraction=(remainder*factor+9999)/10000;
  require(whole<=std::numeric_limits<std::int64_t>::max()-fraction,"research-duration-overflow");
  return whole+fraction;
}
bool blueprintLocked(const State& s,std::string_view bp){return std::any_of(s.jobs.begin(),s.jobs.end(),[&](const auto& j){return locking(j)&&j.blueprint==bp;});}
int units(const Counts& c){int sum=0;for(int n:c){require(n>=0&&n<=inventory::kStationCapacity,"invalid-material-count");sum+=n;}return sum;}
int cargoUnits(const State& s,std::string_view id){auto i=s.cargo.find(std::string(id));return i==s.cargo.end()?0:units(i->second);}
int stationUnits(const State& s,std::string_view station){
  int total=0;auto i=s.stations.find(std::string(station));if(i!=s.stations.end())total+=units(i->second);
  if(station=="KEPLER"){
    total+=static_cast<int>(s.blueprints.size());
    for(const auto& j:s.jobs)if(reserving(j)){const auto& r=recipe(j.recipe,j.revision);total+=j.phase=="queued"?std::max(units(r.inputs),outputUnits(r)):outputUnits(r);}
  }return total;
}
int equipmentReservations(const State& s){return static_cast<int>(std::count_if(s.jobs.begin(),s.jobs.end(),[](const auto& j){return reserving(j)&&recipe(j.recipe,j.revision).product==Recipe::Product::laser;}));}
void validate(const State& s,const inventory::State& inv,std::string_view owner,const std::vector<ships::OwnedShip>& fleet){
  require(s.nextBlueprint>0&&s.nextJob>0&&s.blueprints.size()<=kBlueprintLimit&&s.jobs.size()<=kJobLimit,"industry-state-limit");
  require(s.cargo.size()<=fleet.size()&&s.stations.size()<=2,"industry-location-limit");
  for(const auto& [id,c]:s.cargo){require(std::any_of(fleet.begin(),fleet.end(),[&](const auto& f){return f.instanceId==id;}),"foreign-material-location");units(c);}
  for(const auto& [station,c]:s.stations){require(inventory::stationIndex(station)>=0,"invalid-material-station");units(c);}
  const auto findBlueprint=[&](std::string_view id)->const Blueprint*{auto b=std::find_if(s.blueprints.begin(),s.blueprints.end(),[&](const auto& b){return b.id==id;});return b==s.blueprints.end()?nullptr:&*b;};
  const auto checkEvent=[&](std::string_view event){identity(event,"job-",owner,s.nextJob);};
  std::set<std::string> ids,locked,outputs,originalEvents;int active=0,queued=0;
  for(const auto& b:s.blueprints){
    identity(b.id,"bp-",owner,s.nextBlueprint);
    require(ids.insert(b.id).second&&b.revision==1&&b.runs>=0&&b.runs<=(b.original?0:1),"invalid-blueprint");
    require(b.policyRevision==1&&b.researchLevel>=0&&b.researchLevel<=kMaxResearchLevel,"invalid-blueprint-research");
    require(!b.original||b.origin=="supplier","invalid-original-provenance");
    const Blueprint* source=nullptr;
    if(b.original)require(b.sourceOriginal==b.id,"invalid-original-source");
    else if(b.origin=="supplier")require(b.sourceOriginal.empty()&&b.researchLevel==0,"invalid-vendor-copy-research");
    else{
      identity(b.origin,"bp-",owner,s.nextBlueprint);source=findBlueprint(b.origin);
      require(source&&source->original&&b.sourceOriginal==b.origin&&b.researchLevel<=source->researchLevel,"invalid-copy-source");
    }
    if(b.acquiredEvent!="unknown"){
      if(b.origin=="supplier")require(b.acquiredEvent==b.id,"invalid-acquisition-event");
      else{
        checkEvent(b.acquiredEvent);
        auto j=std::find_if(s.jobs.begin(),s.jobs.end(),[&](const auto& j){return j.id==b.acquiredEvent;});
        if(j!=s.jobs.end())require(j->recipe=="copy-pulse-laser"&&j->phase=="claimed"&&j->output==b.id&&j->sourceOriginal==b.sourceOriginal&&j->researchLevel==b.researchLevel,"invalid-copy-acquisition-event");
      }
    }
    std::set<std::string> events;
    for(std::size_t n=0;n<b.researchEvents.size();++n){
      if(static_cast<int>(n)<b.researchLevel){
        checkEvent(b.researchEvents[n]);
        require(events.insert(b.researchEvents[n]).second,"duplicate-research-event");
        if(b.original)require(originalEvents.insert(b.researchEvents[n]).second,"research-event-shared-by-originals");
        if(source)require(b.researchEvents[n]==source->researchEvents[n],"inconsistent-copy-research-history");
        auto j=std::find_if(s.jobs.begin(),s.jobs.end(),[&](const auto& j){return j.id==b.researchEvents[n];});
        if(j!=s.jobs.end())require(j->recipe=="research-pulse-laser"&&j->phase=="claimed"&&j->blueprint==b.sourceOriginal&&j->nextLevel==static_cast<int>(n)+1,"invalid-research-claim-event");
      }else require(b.researchEvents[n].empty(),"unexpected-research-event");
    }
    if(!b.original&&b.runs==0)require(std::any_of(s.jobs.begin(),s.jobs.end(),[&](const auto& j){return j.phase=="active"&&j.blueprint==b.id;}),"orphan-exhausted-copy");
  }
  ids.clear();
  for(const auto& j:s.jobs){
    identity(j.id,"job-",owner,s.nextJob);require(ids.insert(j.id).second,"duplicate-job");const auto& r=recipe(j.recipe,j.revision);
    require(j.phase=="queued"||j.phase=="active"||j.phase=="ready"||j.phase=="claimed"||j.phase=="cancelled","invalid-job-phase");
    require(j.policyRevision==1&&j.researchLevel>=0&&j.researchLevel<=kMaxResearchLevel,"invalid-job-research");
    const bool research=r.product==Recipe::Product::research;
    const auto duration=research?researchDurationMs(j.nextLevel):r.product==Recipe::Product::laser?assemblyDurationMs(r.durationMs,j.researchLevel):r.durationMs;
    const auto fee=research?researchFee(j.nextLevel):r.fee;
    require(j.durationMs==duration&&j.fee==fee,"invalid-job-acceptance-snapshot");
    require(j.remainingMs>=0&&j.remainingMs<=j.durationMs,"invalid-job-time");
    if(j.phase=="queued"){++queued;require(!j.started&&j.remainingMs==j.durationMs,"invalid-queued-job");}
    if(j.phase=="active"){++active;require(j.started&&j.remainingMs>0,"invalid-active-job");}
    if(j.phase=="ready"||j.phase=="claimed")require(j.started&&j.remainingMs==0,"invalid-complete-job");
    if(j.phase=="cancelled")require(j.started?j.remainingMs>0:j.remainingMs==j.durationMs,"invalid-cancelled-job");
    if(research)require(j.expectedLevel==j.researchLevel&&j.nextLevel==j.expectedLevel+1&&j.nextLevel<=kMaxResearchLevel,"invalid-research-transition");
    else require(j.expectedLevel==0&&j.nextLevel==0,"unexpected-research-transition");
    if(r.product==Recipe::Product::materials){
      require(j.blueprint.empty()&&j.output.empty()&&j.researchLevel==0&&j.sourceOriginal.empty()&&j.blueprintAcquiredEvent=="unknown","unexpected-blueprint-or-asset");
      continue;
    }
    identity(j.blueprint,"bp-",owner,s.nextBlueprint);
    const auto* b=findBlueprint(j.blueprint);
    if(research){
      require(j.output.empty()&&j.sourceOriginal==j.blueprint&&b&&b->original,"invalid-research-target");
      if(locking(j))require(b->researchLevel==j.expectedLevel,"research-level-conflict");
      if(j.phase=="claimed")require(b->researchLevel>=j.nextLevel&&b->researchEvents[static_cast<std::size_t>(j.nextLevel-1)]==j.id,"research-claim-not-applied");
    }else{
      require(!j.output.empty()&&outputs.insert(j.output).second,"invalid-output-identity");
      identity(j.output,r.product==Recipe::Product::laser?"eq-":"bp-",owner,r.product==Recipe::Product::laser?inv.nextEquipment:s.nextBlueprint);
    }
    if(!j.sourceOriginal.empty()){
      identity(j.sourceOriginal,"bp-",owner,s.nextBlueprint);const auto* source=findBlueprint(j.sourceOriginal);
      require(source&&source->original&&source->researchLevel>=j.researchLevel,"invalid-job-source-original");
    }else require(!research&&r.product!=Recipe::Product::copy&&j.researchLevel==0,"missing-job-source-original");
    if(j.blueprintAcquiredEvent!="unknown"){
      if(j.blueprintAcquiredEvent==j.blueprint)identity(j.blueprintAcquiredEvent,"bp-",owner,s.nextBlueprint);
      else{
        checkEvent(j.blueprintAcquiredEvent);
        require(!j.sourceOriginal.empty(),"missing-acquired-copy-source");
        auto acquired=std::find_if(s.jobs.begin(),s.jobs.end(),[&](const auto& old){return old.id==j.blueprintAcquiredEvent;});
        if(acquired!=s.jobs.end())require(acquired->recipe=="copy-pulse-laser"&&acquired->phase=="claimed"&&acquired->output==j.blueprint,"invalid-job-acquisition-event");
      }
    }
    if(b)require(j.sourceOriginal==b->sourceOriginal&&j.blueprintAcquiredEvent==b->acquiredEvent&&(b->original?j.researchLevel<=b->researchLevel:j.researchLevel==b->researchLevel),"job-blueprint-provenance-conflict");
    if(locking(j)){
      require(locked.insert(j.blueprint).second,"blueprint-already-locked");require(b,"job-blueprint-missing");
      require((r.product!=Recipe::Product::copy||b->original)&&(b->original||b->runs==(j.started?0:1)),"invalid-job-blueprint-runs");
      require(j.researchLevel==b->researchLevel&&j.sourceOriginal==b->sourceOriginal&&j.blueprintAcquiredEvent==b->acquiredEvent,"job-blueprint-snapshot-conflict");
    }
    if(r.product==Recipe::Product::laser&&reserving(j))require(std::none_of(inv.equipment.begin(),inv.equipment.end(),[&](const auto& e){return e.id==j.output;}),"job-output-already-delivered");
    if(r.product==Recipe::Product::copy&&reserving(j))require(!findBlueprint(j.output),"copy-already-delivered");
  }
  require(active<=1&&queued<=1&&(!queued||active==1),"industry-queue-limit");capacity(inv);
}
void transfer(inventory::State& inv,const std::vector<ships::OwnedShip>& fleet,std::string_view active,std::string_view item,int n,bool toStation){
  auto f=std::find_if(fleet.begin(),fleet.end(),[&](const auto& f){return f.instanceId==active;});require(f!=fleet.end()&&f->flight.docked&&!f->flight.destroyed,"dock-required");
  int index=itemIndex(item);require(index>=0&&n>0&&n<=inventory::kStationCapacity,"invalid-material-quantity");
  auto& s=inv.industry;auto& carried=s.cargo[f->instanceId][static_cast<std::size_t>(index)];auto& stored=s.stations[inventory::stationId(f->flight.station)][static_cast<std::size_t>(index)];
  auto& from=toStation?carried:stored;auto& to=toStation?stored:carried;require(from>=n&&to<=inventory::kStationCapacity-n,"insufficient-materials");from-=n;to+=n;
  require(inventory::cargoUsed(inv,*f)<=ships::cargoCapacity(*f),"cargo-full");require(inventory::stationUsed(inv,inventory::stationId(f->flight.station))<=inventory::kStationCapacity,"station-full");
}
void extract(inventory::State& inv,std::vector<ships::OwnedShip>& fleet,std::string_view active,std::string_view resource,double multiplier){
  auto f=std::find_if(fleet.begin(),fleet.end(),[&](const auto& f){return f.instanceId==active;});require(f!=fleet.end(),"unknown-ship");auto& flight=f->flight;
  require(std::isfinite(multiplier)&&multiplier>0,"invalid-mining-module");
  int n=itemIndex(resource);require(n>=0&&n<3,"unknown-vein");
  require(!flight.docked&&!flight.destroyed&&ships::definition(*f).miningCapability,"flight-mining-required");
  require(flight.cooldown<=0&&flight::speed(flight)<=flight::kWorkSpeed,"mining-not-ready");
  const auto& vein=veins()[static_cast<std::size_t>(n)];const auto x=vein.x,y=vein.y;require(std::hypot(flight.x-x,flight.y-y)<=flight::kMineRange,"vein-out-of-range");
  require(inventory::cargoUsed(inv,*f)<ships::cargoCapacity(*f),"cargo-full");
  auto& amount=inv.industry.cargo[f->instanceId][static_cast<std::size_t>(n)];require(amount<inventory::kStationCapacity&&inv.industry.extracted[static_cast<std::size_t>(n)]<std::numeric_limits<std::uint64_t>::max(),"extraction-overflow");
  ++amount;++inv.industry.extracted[static_cast<std::size_t>(n)];flight.cooldown=1.25*std::clamp(multiplier,.5,2.0);
}
std::string buyBlueprint(inventory::State& inv,int& credits,std::string_view owner,bool original){
  auto& s=inv.industry;int cost=original?15000:50;require(credits>=cost,"insufficient-credits");
  Blueprint b;b.id=allocate(s.nextBlueprint,"bp-",owner);b.original=original;b.runs=original?0:1;
  b.sourceOriginal=original?b.id:"";b.acquiredEvent=b.id;
  s.blueprints.push_back(b);capacity(inv);credits-=cost;sink(s,cost);return b.id;
}
std::string enqueue(inventory::State& inv,int& credits,std::string_view owner,std::string_view id,std::string_view bp){
  auto& s=inv.industry;const auto& r=recipe(id);prune(s);
  require(r.product!=Recipe::Product::research,"explicit-research-request-required");
  require(std::count_if(s.jobs.begin(),s.jobs.end(),[](const auto& j){return j.phase=="queued";})==0,"queue-full");
  require(credits>=r.fee,"insufficient-credits");
  if(r.product!=Recipe::Product::materials){auto& b=blueprint(s,bp);require(b.original||b.runs==1,"blueprint-exhausted");require(r.product!=Recipe::Product::copy||b.original,"original-required");require(!blueprintLocked(s,bp),"blueprint-locked");}
  else require(bp.empty(),"unexpected-blueprint");
  auto& stock=s.stations["KEPLER"];for(std::size_t n=0;n<stock.size();++n)require(stock[n]>=r.inputs[n],"insufficient-materials");
  Job j;j.id=allocate(s.nextJob,"job-",owner);j.recipe=r.id;j.blueprint=std::string(bp);j.fee=r.fee;j.durationMs=r.durationMs;
  if(!bp.empty()){
    const auto& b=blueprint(s,bp);j.researchLevel=b.researchLevel;j.policyRevision=b.policyRevision;
    j.sourceOriginal=b.sourceOriginal;j.blueprintAcquiredEvent=b.acquiredEvent;
    if(r.product==Recipe::Product::laser)j.durationMs=assemblyDurationMs(r.durationMs,b.researchLevel);
  }
  j.remainingMs=j.durationMs;
  if(r.product==Recipe::Product::laser)j.output=inventory::allocate(inv,owner);
  if(r.product==Recipe::Product::copy)j.output=allocate(s.nextBlueprint,"bp-",owner);
  for(std::size_t n=0;n<stock.size();++n)stock[n]-=r.inputs[n];
  credits-=r.fee;s.jobs.push_back(j);capacity(inv);start(s);return j.id;
}
std::string enqueueResearch(inventory::State& inv,int& credits,std::string_view owner,std::string_view bp,int expected,int next){
  auto& s=inv.industry;auto& b=blueprint(s,bp);
  require(b.original,"original-required");
  require(expected>=0&&expected<kMaxResearchLevel&&next==expected+1&&next<=kMaxResearchLevel,"invalid-research-level");
  require(b.researchLevel==expected,"research-level-conflict");
  require(!blueprintLocked(s,bp),"blueprint-locked");
  require(std::none_of(s.jobs.begin(),s.jobs.end(),[](const auto& j){return j.phase=="queued";}),"queue-full");
  const int fee=researchFee(next);require(credits>=fee,"insufficient-credits");prune(s);
  Job j;j.id=allocate(s.nextJob,"job-",owner);j.recipe="research-pulse-laser";j.blueprint=b.id;
  j.researchLevel=expected;j.expectedLevel=expected;j.nextLevel=next;j.fee=fee;j.durationMs=researchDurationMs(next);j.remainingMs=j.durationMs;
  j.sourceOriginal=b.id;j.blueprintAcquiredEvent=b.acquiredEvent;j.policyRevision=b.policyRevision;
  credits-=fee;s.jobs.push_back(j);capacity(inv);start(s);return j.id;
}
void cancel(inventory::State& inv,int& credits,std::string_view id){
  auto& s=inv.industry;auto& j=job(s,id);require(j.phase=="queued"||j.phase=="active","job-not-cancellable");const auto& r=recipe(j.recipe,j.revision);
  if(!j.started){require(credits<=std::numeric_limits<int>::max()-j.fee,"refund-overflow");credits+=j.fee;auto& stock=s.stations["KEPLER"];for(std::size_t n=0;n<stock.size();++n)stock[n]+=r.inputs[n];}
  j.phase="cancelled";releaseExhausted(s);start(s);capacity(inv);
}
void claim(inventory::State& inv,std::string_view owner,std::string_view id){
  auto& s=inv.industry;auto& j=job(s,id);identity(j.id,"job-",owner,s.nextJob);require(j.phase=="ready","job-not-ready");const auto& r=recipe(j.recipe,j.revision);
  j.phase="claimed";
  if(r.product==Recipe::Product::laser)inv.equipment.push_back({j.output,"pulse-laser","station","","KEPLER",""});
  else if(r.product==Recipe::Product::copy){
    Blueprint b;b.id=j.output;b.origin=j.blueprint;b.revision=j.revision;b.researchLevel=j.researchLevel;
    b.policyRevision=j.policyRevision;b.sourceOriginal=j.sourceOriginal;b.acquiredEvent=j.id;
    const auto& source=blueprint(s,j.sourceOriginal);
    for(int n=0;n<j.researchLevel;++n)b.researchEvents[static_cast<std::size_t>(n)]=source.researchEvents[static_cast<std::size_t>(n)];
    s.blueprints.push_back(std::move(b));
  }
  else if(r.product==Recipe::Product::research){
    auto& b=blueprint(s,j.blueprint);require(b.original&&b.researchLevel==j.expectedLevel&&j.nextLevel==j.expectedLevel+1&&j.nextLevel<=kMaxResearchLevel,"research-level-conflict");
    require(b.researchEvents[static_cast<std::size_t>(j.nextLevel-1)].empty(),"research-already-applied");
    b.researchLevel=j.nextLevel;b.researchEvents[static_cast<std::size_t>(j.nextLevel-1)]=j.id;
  }
  else{auto& stock=s.stations["KEPLER"];for(std::size_t n=0;n<stock.size();++n)stock[n]+=r.outputs[n];}
  capacity(inv);
}
bool advance(inventory::State& inv,std::int64_t elapsed){
  require(elapsed>=0,"negative-job-time");auto& s=inv.industry;bool changed=start(s);
  for(int step=0;step<2&&elapsed>0;++step){auto j=std::find_if(s.jobs.begin(),s.jobs.end(),[](const auto& j){return j.phase=="active";});if(j==s.jobs.end())break;
    const auto amount=std::min(j->remainingMs,elapsed);j->remainingMs-=amount;elapsed-=amount;changed=changed||amount>0;
    if(j->remainingMs==0){j->phase="ready";releaseExhausted(s);start(s);}else break;
  }return changed;
}
std::vector<std::string> view(const State& s,std::string_view active,std::size_t offset,std::string_view station,bool researchView){
  std::vector<std::string> rows;
  for(const auto& j:s.jobs){
    // Old clients do not know this recipe or its longer duration bounds. Keep
    // their G3 page parseable; research visibility requires the new capability.
    if(!researchView&&j.recipe=="research-pulse-laser")continue;
    std::string row="INDUSTRY JOB id="+j.id+" recipe="+j.recipe+" revision="+std::to_string(j.revision)+" phase="+j.phase+" remaining-ms="+std::to_string(j.remainingMs)+" blueprint="+(j.blueprint.empty()?"none":j.blueprint)+" output="+(j.output.empty()?"none":j.output);
    if(researchView)row+=" level="+std::to_string(j.researchLevel)+" expected-level="+std::to_string(j.expectedLevel)+" next-level="+std::to_string(j.nextLevel)+" policy="+std::to_string(j.policyRevision)+" fee="+std::to_string(j.fee)+" duration-ms="+std::to_string(j.durationMs)+" source-original="+(j.sourceOriginal.empty()?"none":j.sourceOriginal)+" acquired-event="+j.blueprintAcquiredEvent;
    rows.push_back(std::move(row));
  }
  for(const auto& b:s.blueprints){
    std::string row="INDUSTRY BLUEPRINT id="+b.id+" original="+std::to_string(b.original)+" runs="+std::to_string(b.runs)+" revision="+std::to_string(b.revision)+" origin="+b.origin;
    if(researchView){
      std::string events;for(const auto& e:b.researchEvents){if(!events.empty())events+=',';events+=e.empty()?"-":e;}
      row+=" level="+std::to_string(b.researchLevel)+" policy="+std::to_string(b.policyRevision)+" source-original="+(b.sourceOriginal.empty()?"none":b.sourceOriginal)+" acquired-event="+b.acquiredEvent+" research-events="+events+" locked="+std::to_string(blueprintLocked(s,b.id));
    }
    rows.push_back(std::move(row));
  }
  auto c=s.cargo.find(std::string(active));auto st=s.stations.find(std::string(station));
  for(std::size_t n=0;n<catalogue.size();++n)rows.push_back("INDUSTRY MATERIAL id="+std::string(catalogue[n].id)+" cargo="+std::to_string(c==s.cargo.end()?0:c->second[n])+" stored="+std::to_string(st==s.stations.end()?0:st->second[n]));
  require(offset<=rows.size(),"invalid-industry-page");auto end=std::min(offset+8,rows.size());
  std::vector<std::string> out{"INDUSTRY META station="+std::string(station)+" offset="+std::to_string(offset)+" next-page="+(end==rows.size()?"end":std::to_string(end))+" total="+std::to_string(rows.size())};
  out.insert(out.end(),rows.begin()+static_cast<std::ptrdiff_t>(offset),rows.begin()+static_cast<std::ptrdiff_t>(end));out.push_back("INDUSTRY END");return out;
}
void write(std::ostream& out,std::string_view owner,const State& s){
  const auto token=[](const std::string& v)->const std::string&{static const std::string empty="-";return v.empty()?empty:v;};
  out<<"W\t"<<owner<<"\tMETA\t"<<s.nextBlueprint<<'\t'<<s.nextJob<<'\t'<<s.currencySunk;
  for(auto n:s.extracted)out<<'\t'<<n;
  out<<'\t'<<s.blueprints.size()<<'\t'<<s.jobs.size()<<'\t'<<s.cargo.size()<<'\t'<<s.stations.size()<<'\n';
  for(const auto& b:s.blueprints){
    out<<"W\t"<<owner<<"\tBP\t"<<b.id<<'\t'<<b.original<<'\t'<<b.runs<<'\t'<<b.revision<<'\t'<<b.origin
      <<'\t'<<b.researchLevel<<'\t'<<b.policyRevision<<'\t'<<token(b.sourceOriginal)<<'\t'<<b.acquiredEvent;
    for(const auto& e:b.researchEvents)out<<'\t'<<token(e);
    out<<'\n';
  }
  for(const auto& j:s.jobs)out<<"W\t"<<owner<<"\tJOB\t"<<j.id<<'\t'<<j.recipe<<'\t'<<j.revision<<'\t'<<j.phase<<'\t'<<j.remainingMs<<'\t'<<j.started<<'\t'<<token(j.blueprint)<<'\t'<<token(j.output)
    <<'\t'<<j.researchLevel<<'\t'<<j.expectedLevel<<'\t'<<j.nextLevel<<'\t'<<j.policyRevision<<'\t'<<j.fee<<'\t'<<j.durationMs<<'\t'<<token(j.sourceOriginal)<<'\t'<<j.blueprintAcquiredEvent<<'\n';
  for(const auto& place:{std::pair{"CARGO",&s.cargo},std::pair{"STATION",&s.stations}})
    for(const auto& [id,c]:*place.second){out<<"W\t"<<owner<<'\t'<<place.first<<'\t'<<id;for(int n:c)out<<'\t'<<n;out<<'\n';}
  out<<"W\t"<<owner<<"\tEND\n";
}
void read(State& s,LoadCounts& load,const std::vector<std::string>& f,int schema){
  require(schema==1||schema==2,"unsupported-industry-schema");
  require(f.size()>=3&&!load.end,"invalid-industry-record-order");const auto& kind=f[2];
  const auto text=[](const std::string& v){return v=="-"?std::string{}:v;};
  const auto legacySnapshot=[&](Job& j){
    const auto& r=recipe(j.recipe,j.revision);require(r.product!=Recipe::Product::research,"research-requires-schema2");
    j.fee=r.fee;j.durationMs=r.durationMs;
    auto b=std::find_if(s.blueprints.begin(),s.blueprints.end(),[&](const auto& b){return b.id==j.blueprint;});
    if(b!=s.blueprints.end())j.sourceOriginal=b->sourceOriginal;
  };
  if(kind=="META"){
    require(!load.meta&&f.size()==13,"invalid-industry-metadata");load.meta=true;
    s.nextBlueprint=number(f[3]);s.nextJob=number(f[4]);s.currencySunk=number(f[5]);for(std::size_t n=0;n<3;++n)s.extracted[n]=number(f[6+n]);
    for(std::size_t n=0;n<4;++n){auto v=number(f[9+n]);require(v<=(n==0?kBlueprintLimit:n==1?kJobLimit:n==2?256:2),"industry-record-limit");load.expected[n]=static_cast<std::size_t>(v);}return;
  }
  require(load.meta,"industry-metadata-required");
  if(kind=="END"){require(f.size()==3&&load.expected==load.seen,"incomplete-industry-records");load.end=true;return;}
  std::size_t index=kind=="BP"?0:kind=="JOB"?1:kind=="CARGO"?2:kind=="STATION"?3:4;
  require(index<4,"unknown-industry-record");require(load.seen[index]<load.expected[index],"extra-industry-record");++load.seen[index];
  if(kind=="BP"){
    require(f.size()==(schema==1?8:15)&&number(f[4])<=1&&number(f[5])<=1&&number(f[6])==1,"invalid-blueprint-record");
    Blueprint b;b.id=f[3];b.original=number(f[4])==1;b.runs=static_cast<int>(number(f[5]));b.origin=f[7];
    if(schema==1)b.sourceOriginal=b.original?b.id:b.origin=="supplier"?"":b.origin;
    else{
      require(number(f[8])<=kMaxResearchLevel&&number(f[9])==1,"invalid-blueprint-research-record");
      b.researchLevel=static_cast<int>(number(f[8]));b.sourceOriginal=text(f[10]);b.acquiredEvent=f[11];
      for(std::size_t n=0;n<3;++n)b.researchEvents[n]=text(f[12+n]);
    }
    s.blueprints.push_back(std::move(b));
    if(schema==1)for(auto& j:s.jobs)legacySnapshot(j);
  }else if(kind=="JOB"){
    require(f.size()==(schema==1?11:19)&&number(f[5])==1&&number(f[7])<=2400000&&number(f[8])<=1,"invalid-job-record");
    Job j;j.id=f[3];j.recipe=f[4];j.phase=f[6];j.remainingMs=static_cast<std::int64_t>(number(f[7]));j.started=number(f[8])==1;j.blueprint=text(f[9]);j.output=text(f[10]);
    if(schema==1)legacySnapshot(j);
    else{
      require(number(f[11])<=kMaxResearchLevel&&number(f[12])<=kMaxResearchLevel&&number(f[13])<=kMaxResearchLevel&&number(f[14])==1&&number(f[15])<=1000&&number(f[16])<=2400000,"invalid-job-snapshot-record");
      j.researchLevel=static_cast<int>(number(f[11]));j.expectedLevel=static_cast<int>(number(f[12]));j.nextLevel=static_cast<int>(number(f[13]));j.fee=static_cast<int>(number(f[15]));j.durationMs=static_cast<std::int64_t>(number(f[16]));j.sourceOriginal=text(f[17]);j.blueprintAcquiredEvent=f[18];
    }
    s.jobs.push_back(std::move(j));
  }else{
    require(f.size()==4+kItemCount,"invalid-material-record");Counts c{};for(std::size_t n=0;n<c.size();++n){auto v=number(f[4+n]);require(v<=inventory::kStationCapacity,"material-count-limit");c[n]=static_cast<int>(v);}
    auto& places=kind=="CARGO"?s.cargo:s.stations;require(places.emplace(f[3],c).second,"duplicate-material-location");
  }
}
void finishRead(const State& s,const LoadCounts& c){
  require(c.meta&&c.end&&c.expected==c.seen&&c.expected==std::array<std::size_t,4>{s.blueprints.size(),s.jobs.size(),s.cargo.size(),s.stations.size()},"incomplete-industry-state");
}
} // namespace helion::industry
