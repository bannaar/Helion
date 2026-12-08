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
bool locking(const Job& j){return j.phase=="queued"||j.phase=="active";}
int outputUnits(const Recipe& r){return r.product==Recipe::Product::materials?units(r.outputs):1;}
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
  sink(s,r.fee);i->started=true;i->phase="active";return true;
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
const Recipe& recipe(std::string_view id,int revision){for(const auto& r:recipes())if(id==r.id&&revision==r.revision)return r;throw std::runtime_error("unknown-recipe-revision");}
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
  std::set<std::string> ids,locked,outputs;int active=0,queued=0;
  for(const auto& b:s.blueprints){identity(b.id,"bp-",owner,s.nextBlueprint);require(ids.insert(b.id).second&&b.revision==1&&b.runs>=0&&b.runs<=(b.original?0:1),"invalid-blueprint");
    require(!b.original||b.origin=="supplier","invalid-original-provenance");
    if(b.origin!="supplier")identity(b.origin,"bp-",owner,s.nextBlueprint);
    if(!b.original&&b.runs==0)require(std::any_of(s.jobs.begin(),s.jobs.end(),[&](const auto& j){return j.phase=="active"&&j.blueprint==b.id;}),"orphan-exhausted-copy");
  }
  ids.clear();
  for(const auto& j:s.jobs){
    identity(j.id,"job-",owner,s.nextJob);require(ids.insert(j.id).second,"duplicate-job");const auto& r=recipe(j.recipe,j.revision);
    require(j.phase=="queued"||j.phase=="active"||j.phase=="ready"||j.phase=="claimed"||j.phase=="cancelled","invalid-job-phase");
    require(j.remainingMs>=0&&j.remainingMs<=r.durationMs,"invalid-job-time");
    if(j.phase=="queued"){++queued;require(!j.started&&j.remainingMs==r.durationMs,"invalid-queued-job");}
    if(j.phase=="active"){++active;require(j.started&&j.remainingMs>0,"invalid-active-job");}
    if(j.phase=="ready"||j.phase=="claimed")require(j.started&&j.remainingMs==0,"invalid-complete-job");
    if(r.product==Recipe::Product::materials)require(j.blueprint.empty()&&j.output.empty(),"unexpected-blueprint-or-asset");
    else{
      identity(j.blueprint,"bp-",owner,s.nextBlueprint);require(!j.output.empty()&&outputs.insert(j.output).second,"invalid-output-identity");
      identity(j.output,r.product==Recipe::Product::laser?"eq-":"bp-",owner,r.product==Recipe::Product::laser?inv.nextEquipment:s.nextBlueprint);
      if(locking(j)){
        require(locked.insert(j.blueprint).second,"blueprint-already-locked");auto b=std::find_if(s.blueprints.begin(),s.blueprints.end(),[&](const auto& b){return b.id==j.blueprint;});require(b!=s.blueprints.end(),"job-blueprint-missing");
        require((r.product!=Recipe::Product::copy||b->original)&&(b->original||b->runs==(j.started?0:1)),"invalid-job-blueprint-runs");
      }
      if(r.product==Recipe::Product::laser&&reserving(j))require(std::none_of(inv.equipment.begin(),inv.equipment.end(),[&](const auto& e){return e.id==j.output;}),"job-output-already-delivered");
      if(r.product==Recipe::Product::copy&&reserving(j))require(std::none_of(s.blueprints.begin(),s.blueprints.end(),[&](const auto& b){return b.id==j.output;}),"copy-already-delivered");
    }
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
  Blueprint b{allocate(s.nextBlueprint,"bp-",owner),original,original?0:1,1,"supplier"};s.blueprints.push_back(b);capacity(inv);credits-=cost;sink(s,cost);return b.id;
}
std::string enqueue(inventory::State& inv,int& credits,std::string_view owner,std::string_view id,std::string_view bp){
  auto& s=inv.industry;const auto& r=recipe(id);prune(s);
  require(std::count_if(s.jobs.begin(),s.jobs.end(),[](const auto& j){return j.phase=="queued";})==0,"queue-full");
  require(credits>=r.fee,"insufficient-credits");
  if(r.product!=Recipe::Product::materials){auto& b=blueprint(s,bp);require(b.original||b.runs==1,"blueprint-exhausted");require(r.product!=Recipe::Product::copy||b.original,"original-required");require(std::none_of(s.jobs.begin(),s.jobs.end(),[&](const auto& j){return locking(j)&&j.blueprint==bp;}),"blueprint-locked");}
  else require(bp.empty(),"unexpected-blueprint");
  auto& stock=s.stations["KEPLER"];for(std::size_t n=0;n<stock.size();++n)require(stock[n]>=r.inputs[n],"insufficient-materials");
  Job j;j.id=allocate(s.nextJob,"job-",owner);j.recipe=r.id;j.remainingMs=r.durationMs;j.blueprint=std::string(bp);
  if(r.product==Recipe::Product::laser)j.output=inventory::allocate(inv,owner);
  if(r.product==Recipe::Product::copy)j.output=allocate(s.nextBlueprint,"bp-",owner);
  for(std::size_t n=0;n<stock.size();++n)stock[n]-=r.inputs[n];
  credits-=r.fee;s.jobs.push_back(j);capacity(inv);start(s);return j.id;
}
void cancel(inventory::State& inv,int& credits,std::string_view id){
  auto& s=inv.industry;auto& j=job(s,id);require(j.phase=="queued"||j.phase=="active","job-not-cancellable");const auto& r=recipe(j.recipe,j.revision);
  if(!j.started){require(credits<=std::numeric_limits<int>::max()-r.fee,"refund-overflow");credits+=r.fee;auto& stock=s.stations["KEPLER"];for(std::size_t n=0;n<stock.size();++n)stock[n]+=r.inputs[n];}
  j.phase="cancelled";releaseExhausted(s);start(s);capacity(inv);
}
void claim(inventory::State& inv,std::string_view owner,std::string_view id){
  auto& s=inv.industry;auto& j=job(s,id);identity(j.id,"job-",owner,s.nextJob);require(j.phase=="ready","job-not-ready");const auto& r=recipe(j.recipe,j.revision);
  j.phase="claimed";
  if(r.product==Recipe::Product::laser)inv.equipment.push_back({j.output,"pulse-laser","station","","KEPLER",""});
  else if(r.product==Recipe::Product::copy)s.blueprints.push_back({j.output,false,1,j.revision,j.blueprint});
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
std::vector<std::string> view(const State& s,std::string_view active,std::size_t offset,std::string_view station){
  std::vector<std::string> rows;
  for(const auto& j:s.jobs)rows.push_back("INDUSTRY JOB id="+j.id+" recipe="+j.recipe+" revision="+std::to_string(j.revision)+" phase="+j.phase+" remaining-ms="+std::to_string(j.remainingMs)+" blueprint="+(j.blueprint.empty()?"none":j.blueprint)+" output="+(j.output.empty()?"none":j.output));
  for(const auto& b:s.blueprints)rows.push_back("INDUSTRY BLUEPRINT id="+b.id+" original="+std::to_string(b.original)+" runs="+std::to_string(b.runs)+" revision="+std::to_string(b.revision)+" origin="+b.origin);
  auto c=s.cargo.find(std::string(active));auto st=s.stations.find(std::string(station));
  for(std::size_t n=0;n<catalogue.size();++n)rows.push_back("INDUSTRY MATERIAL id="+std::string(catalogue[n].id)+" cargo="+std::to_string(c==s.cargo.end()?0:c->second[n])+" stored="+std::to_string(st==s.stations.end()?0:st->second[n]));
  require(offset<=rows.size(),"invalid-industry-page");auto end=std::min(offset+8,rows.size());
  std::vector<std::string> out{"INDUSTRY META station="+std::string(station)+" offset="+std::to_string(offset)+" next-page="+(end==rows.size()?"end":std::to_string(end))+" total="+std::to_string(rows.size())};
  out.insert(out.end(),rows.begin()+static_cast<std::ptrdiff_t>(offset),rows.begin()+static_cast<std::ptrdiff_t>(end));out.push_back("INDUSTRY END");return out;
}
void write(std::ostream& out,std::string_view owner,const State& s){
  out<<"W\t"<<owner<<"\tMETA\t"<<s.nextBlueprint<<'\t'<<s.nextJob<<'\t'<<s.currencySunk;
  for(auto n:s.extracted)out<<'\t'<<n;
  out<<'\t'<<s.blueprints.size()<<'\t'<<s.jobs.size()<<'\t'<<s.cargo.size()<<'\t'<<s.stations.size()<<'\n';
  for(const auto& b:s.blueprints)out<<"W\t"<<owner<<"\tBP\t"<<b.id<<'\t'<<b.original<<'\t'<<b.runs<<'\t'<<b.revision<<'\t'<<b.origin<<'\n';
  for(const auto& j:s.jobs)out<<"W\t"<<owner<<"\tJOB\t"<<j.id<<'\t'<<j.recipe<<'\t'<<j.revision<<'\t'<<j.phase<<'\t'<<j.remainingMs<<'\t'<<j.started<<'\t'<<(j.blueprint.empty()?"-":j.blueprint)<<'\t'<<(j.output.empty()?"-":j.output)<<'\n';
  for(const auto& place:{std::pair{"CARGO",&s.cargo},std::pair{"STATION",&s.stations}})
    for(const auto& [id,c]:*place.second){out<<"W\t"<<owner<<'\t'<<place.first<<'\t'<<id;for(int n:c)out<<'\t'<<n;out<<'\n';}
  out<<"W\t"<<owner<<"\tEND\n";
}
void read(State& s,LoadCounts& load,const std::vector<std::string>& f){
  require(f.size()>=3&&!load.end,"invalid-industry-record-order");const auto& kind=f[2];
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
    require(f.size()==8&&number(f[4])<=1&&number(f[5])<=1&&number(f[6])==1,"invalid-blueprint-record");
    s.blueprints.push_back({f[3],number(f[4])==1,static_cast<int>(number(f[5])),1,f[7]});
  }else if(kind=="JOB"){
    require(f.size()==11&&number(f[5])==1&&number(f[7])<=720000&&number(f[8])<=1,"invalid-job-record");
    Job j;j.id=f[3];j.recipe=f[4];j.phase=f[6];j.remainingMs=static_cast<std::int64_t>(number(f[7]));j.started=number(f[8])==1;j.blueprint=f[9]=="-"?"":f[9];j.output=f[10]=="-"?"":f[10];s.jobs.push_back(j);
  }else{
    require(f.size()==4+kItemCount,"invalid-material-record");Counts c{};for(std::size_t n=0;n<c.size();++n){auto v=number(f[4+n]);require(v<=inventory::kStationCapacity,"material-count-limit");c[n]=static_cast<int>(v);}
    auto& places=kind=="CARGO"?s.cargo:s.stations;require(places.emplace(f[3],c).second,"duplicate-material-location");
  }
}
void finishRead(const State& s,const LoadCounts& c){
  require(c.meta&&c.end&&c.expected==c.seen&&c.expected==std::array<std::size_t,4>{s.blueprints.size(),s.jobs.size(),s.cargo.size(),s.stations.size()},"incomplete-industry-state");
}
} // namespace helion::industry
