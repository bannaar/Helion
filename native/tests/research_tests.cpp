#include "shared/industry.h"
#include "shared/inventory.h"

#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

using namespace helion;
namespace {
void check(bool value,const char* message){if(!value)throw std::runtime_error(message);}
void rejects(const std::function<void()>& f){bool rejected=false;try{f();}catch(const std::exception&){rejected=true;}check(rejected,"expected rejection");}
const industry::Blueprint& bp(const inventory::State& s,const std::string& id){for(const auto& b:s.industry.blueprints)if(b.id==id)return b;throw std::runtime_error("missing test blueprint");}
const industry::Job& job(const inventory::State& s,const std::string& id){for(const auto& j:s.industry.jobs)if(j.id==id)return j;throw std::runtime_error("missing test job");}
std::string serial(const industry::State& s){std::ostringstream out;industry::write(out,"alice",s);return out.str();}
industry::State load(std::string text,int schema=2){
  industry::State result;industry::LoadCounts counts;std::istringstream in(text);std::string line;
  while(std::getline(in,line)){
    std::vector<std::string> fields;std::istringstream row(line);std::string field;
    while(std::getline(row,field,'\t'))fields.push_back(field);
    industry::read(result,counts,fields,schema);
  }
  industry::finishRead(result,counts);return result;
}
std::string legacy(const industry::State& s){
  std::istringstream in(serial(s));std::string line;std::ostringstream out;
  while(std::getline(in,line)){
    std::vector<std::string> fields;std::istringstream row(line);std::string field;
    while(std::getline(row,field,'\t'))fields.push_back(field);
    if(fields[2]=="BP")fields.resize(8);
    if(fields[2]=="JOB")fields.resize(11);
    for(std::size_t n=0;n<fields.size();++n){if(n)out<<'\t';out<<fields[n];}out<<'\n';
  }
  return out.str();
}
inventory::State fresh(const std::vector<ships::OwnedShip>& fleet){inventory::State s;std::vector<inventory::Relocation> moves;inventory::importLegacy(s,"alice",fleet,moves);return s;}
void components(inventory::State& s,int count){const auto& inputs=industry::recipe("pulse-laser").inputs;for(std::size_t n=0;n<inputs.size();++n)s.industry.stations["KEPLER"][n]=inputs[n]*count;}
}
int main(){
 try{
  // These are accelerated model fixtures, not wall-clock/full-duration evidence.
  check(industry::recipes().size()==13,"G3 recipe catalogue changed");
  check(industry::researchFee(1)==250&&industry::researchFee(2)==500&&industry::researchFee(3)==1000,"research fee policy");
  check(industry::researchDurationMs(1)==600000&&industry::researchDurationMs(2)==1200000&&industry::researchDurationMs(3)==2400000,"productive research policy");
  check(industry::assemblyDurationMs(720000,0)==720000&&industry::assemblyDurationMs(720000,1)==684000&&industry::assemblyDurationMs(720000,2)==648000&&industry::assemblyDurationMs(720000,3)==612000,"assembly research policy");
  check(industry::assemblyDurationMs(1,3)==1&&industry::assemblyDurationMs(20,1)==19&&industry::assemblyDurationMs(21,1)==20,"ceil millisecond rounding");
  const auto maximum=std::numeric_limits<std::int64_t>::max();
  check(industry::assemblyDurationMs(maximum,0)==maximum,"level zero overflow at int64 bound");
  check(industry::assemblyDurationMs(maximum,3)==(maximum/20)*17+((maximum%20)*17+19)/20,"bounded huge duration calculation");
  rejects([]{industry::researchFee(0);});rejects([]{industry::researchDurationMs(4);});
  rejects([]{industry::assemblyDurationMs(-1,1);});rejects([]{industry::assemblyDurationMs(0,1);});rejects([]{industry::assemblyDurationMs(1,4);});
  std::vector<ships::OwnedShip> fleet{ships::makeStarterShip("alice")};
  auto s=fresh(fleet);int money=100000;
  const auto original=industry::buyBlueprint(s,money,"alice",true);
  const auto other=industry::buyBlueprint(s,money,"alice",true);
  const auto vendor=industry::buyBlueprint(s,money,"alice",false);
  check(money==69950&&bp(s,original).acquiredEvent==original&&bp(s,original).sourceOriginal==original,"original acquisition cost/provenance");
  check(bp(s,vendor).researchLevel==0&&bp(s,vendor).sourceOriginal.empty(),"vendor copy level zero");
  components(s,5);
  rejects([&]{industry::enqueueResearch(s,money,"alice",vendor,0,1);});
  rejects([&]{industry::enqueueResearch(s,money,"alice","bp-626f62-1",0,1);});
  rejects([&]{industry::enqueueResearch(s,money,"alice",original,0,2);});
  rejects([&]{industry::enqueue(s,money,"alice","research-pulse-laser",original);});
  int poor=249;const auto before=serial(s.industry);
  rejects([&]{industry::enqueueResearch(s,poor,"alice",original,0,1);});
  check(poor==249&&serial(s.industry)==before,"insufficient funds mutated state");
  const auto first=industry::enqueueResearch(s,money,"alice",original,0,1);
  const auto sunk=s.industry.currencySunk;
  const auto second=industry::enqueueResearch(s,money,"alice",other,0,1);
  check(job(s,first).phase=="active"&&job(s,second).phase=="queued"&&s.industry.currencySunk==sunk,"research shared queue/reserved fee");
  auto conflict=s;conflict.industry.jobs.back().blueprint=original;conflict.industry.jobs.back().sourceOriginal=original;conflict.industry.jobs.back().blueprintAcquiredEvent=original;
  rejects([&]{inventory::validate(conflict,"alice",fleet);});
  rejects([&]{industry::enqueue(s,money,"alice","refine-alloy");});
  rejects([&]{industry::enqueue(s,money,"alice","copy-pulse-laser",original);});
  rejects([&]{industry::enqueue(s,money,"alice","pulse-laser",original);});
  auto cash=money;industry::cancel(s,money,second);check(money==cash+250&&s.industry.currencySunk==sunk,"queued research refund");
  cash=money;industry::cancel(s,money,first);check(money==cash&&bp(s,original).researchLevel==0&&!industry::blueprintLocked(s.industry,original),"active research cancellation");
  // All levels apply only at claim. Ready research retains the lock.
  for(int level=1;level<=3;++level){
    const auto id=industry::enqueueResearch(s,money,"alice",original,level-1,level);
    const auto accepted=job(s,id);check(accepted.fee==industry::researchFee(level)&&accepted.durationMs==industry::researchDurationMs(level)&&accepted.output.empty(),"research acceptance facts");
    const auto legacyView=industry::view(s.industry,fleet[0].instanceId,0,"KEPLER",false);
    check(std::none_of(legacyView.begin(),legacyView.end(),[](const auto& row){return row.find("recipe=research-pulse-laser")!=std::string::npos;}),"legacy view contains unsupported research recipe");
    const auto researchView=industry::view(s.industry,fleet[0].instanceId,0,"KEPLER",true);
    check(std::any_of(researchView.begin(),researchView.end(),[](const auto& row){return row.find("recipe=research-pulse-laser")!=std::string::npos;}),"negotiated view lost research job");
    const auto used=inventory::stationUsed(s,"KEPLER");
    industry::advance(s,accepted.durationMs-1);check(job(s,id).phase=="active"&&bp(s,original).researchLevel==level-1,"premature research progress");
    industry::advance(s,1);check(job(s,id).phase=="ready"&&industry::blueprintLocked(s.industry,original),"ready research lock missing");
    rejects([&]{industry::cancel(s,money,id);});
    rejects([&]{industry::enqueue(s,money,"alice","copy-pulse-laser",original);});
    rejects([&]{industry::enqueue(s,money,"alice","pulse-laser",original);});
    industry::claim(s,"alice",id);check(bp(s,original).researchLevel==level&&bp(s,original).researchEvents[static_cast<std::size_t>(level-1)]==id,"claimed level/event missing");
    check(!industry::blueprintLocked(s.industry,original)&&inventory::stationUsed(s,"KEPLER")==used,"research output capacity changed");
    rejects([&]{industry::claim(s,"alice",id);});
    inventory::validate(s,"alice",fleet);
    const auto assembly=industry::enqueue(s,money,"alice","pulse-laser",original);
    const std::int64_t expected[]={720000,684000,648000,612000};
    check(job(s,assembly).durationMs==expected[level]&&job(s,assembly).fee==40,"accepted assembly duration/fee");
    industry::advance(s,expected[level]);industry::claim(s,"alice",assembly);
    inventory::validate(s,"alice",fleet);
  }
  rejects([&]{industry::enqueueResearch(s,money,"alice",original,3,4);});
  check(bp(s,vendor).researchLevel==0&&bp(s,vendor).runs==1,"research modified old vendor copy");
  // Copy snapshot is accepted while level one, claimed after original level two.
  auto immutable=fresh(fleet);int budget=100000;const auto source=industry::buyBlueprint(immutable,budget,"alice",true);components(immutable,3);
  auto research=industry::enqueueResearch(immutable,budget,"alice",source,0,1);industry::advance(immutable,600000);industry::claim(immutable,"alice",research);
  auto copying=industry::enqueue(immutable,budget,"alice","copy-pulse-laser",source);const auto output=job(immutable,copying).output;
  check(job(immutable,copying).durationMs==60000&&job(immutable,copying).fee==50,"copy recipe changed");
  industry::advance(immutable,60000);check(!industry::blueprintLocked(immutable.industry,source),"copy ready lock behavior changed");
  research=industry::enqueueResearch(immutable,budget,"alice",source,1,2);industry::advance(immutable,1200000);industry::claim(immutable,"alice",research);
  industry::claim(immutable,"alice",copying);
  check(bp(immutable,output).researchLevel==1&&bp(immutable,output).sourceOriginal==source&&bp(immutable,output).acquiredEvent==copying,"copy snapshot/provenance changed after acceptance");
  rejects([&]{industry::enqueueResearch(immutable,budget,"alice",output,1,2);});
  rejects([&]{industry::enqueue(immutable,budget,"alice","copy-pulse-laser",output);});
  const auto manufacturing=industry::enqueue(immutable,budget,"alice","pulse-laser",output);
  research=industry::enqueueResearch(immutable,budget,"alice",source,2,3);
  check(job(immutable,manufacturing).durationMs==684000&&job(immutable,research).phase=="queued","accepted copy manufacturing snapshot");
  industry::advance(immutable,684000);industry::claim(immutable,"alice",manufacturing);
  industry::advance(immutable,2400000);industry::claim(immutable,"alice",research);
  check(job(immutable,manufacturing).durationMs==684000&&job(immutable,manufacturing).researchLevel==1,"later research changed accepted manufacture");
  check(immutable.equipment.back().definition=="pulse-laser","research changed product identity");inventory::validate(immutable,"alice",fleet);
  // Strict round-trip and malformed facts, locks, references, events rejected.
  auto round=immutable;round.industry=load(serial(immutable.industry));check(serial(round.industry)==serial(immutable.industry),"schema two round-trip");inventory::validate(round,"alice",fleet);
  auto invalid=round;invalid.industry.blueprints[0].researchLevel=4;rejects([&]{inventory::validate(invalid,"alice",fleet);});
  invalid=round;invalid.industry.jobs[0].durationMs++;rejects([&]{inventory::validate(invalid,"alice",fleet);});
  invalid=round;invalid.industry.blueprints[0].researchEvents[1]=invalid.industry.blueprints[0].researchEvents[0];rejects([&]{inventory::validate(invalid,"alice",fleet);});
  invalid=round;invalid.industry.jobs[0].sourceOriginal="bp-626f62-1";rejects([&]{inventory::validate(invalid,"alice",fleet);});
  invalid=round;invalid.industry.jobs[0].nextLevel=3;rejects([&]{inventory::validate(invalid,"alice",fleet);});
  rejects([&]{load(serial(round.industry),99);});
  // Explicit schema one conversion preserves an exhausted copy's missing source.
  auto old=fresh(fleet);int oldCash=1500;const auto oldCopy=industry::buyBlueprint(old,oldCash,"alice",false);components(old,1);
  const auto oldJob=industry::enqueue(old,oldCash,"alice","pulse-laser",oldCopy);industry::advance(old,720000);
  check(old.industry.blueprints.empty(),"legacy exhausted copy fixture");
  auto migrated=old;migrated.industry=load(legacy(old.industry),1);inventory::validate(migrated,"alice",fleet);
  check(job(migrated,oldJob).remainingMs==0&&job(migrated,oldJob).durationMs==720000&&job(migrated,oldJob).sourceOriginal.empty()&&job(migrated,oldJob).blueprintAcquiredEvent=="unknown","invented legacy provenance or changed accepted work");
  auto migratedAgain=migrated;migratedAgain.industry=load(serial(migrated.industry));check(serial(migratedAgain.industry)==serial(migrated.industry),"repeat conversion reset progress");
  // Bounded terminal history cannot erase the original's claimed research chain.
  round.industry.stations["KEPLER"][0]=40;
  for(int n=0;n<40;++n){auto id=industry::enqueue(round,budget,"alice","refine-alloy");industry::advance(round,10000);industry::claim(round,"alice",id);}
  check(round.industry.jobs.size()<=industry::kJobLimit&&round.industry.blueprints[0].researchLevel==3,"history pruning lost research");inventory::validate(round,"alice",fleet);
  bool labelled=false;for(const auto& row:industry::view(round.industry,fleet[0].instanceId,0,"KEPLER",true))if(row.find("duration-ms=")!=std::string::npos)labelled=true;
  check(labelled,"research view lacks accepted duration");
  std::cout<<"PASS accelerated G4 model: levels0-3, costs, locks, queue/cancel, immutable copies/durations, ceil/bounds, strict schema/provenance and pruning\n";
  return 0;
 }catch(const std::exception& e){std::cerr<<"FAIL research model: "<<e.what()<<'\n';return 1;}
}
