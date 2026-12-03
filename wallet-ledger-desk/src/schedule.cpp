#include "wallet.hpp"
namespace wallet {
namespace {
string occurrence_ref(const Schedule& s) {
    return "schedule:"+s.id+":"+std::to_string(s.next);
}
Outcome execute(State& state,Schedule& s) {
    auto result=transfer(state,occurrence_ref(s),s.from,s.to,s.amount);
    s.next+=s.interval;
    return result;
}
std::vector<Schedule*> due(State& state,int day) {
    std::vector<Schedule*> result;
    for (auto& s:state.schedules) {
        if (s.next<=day) result.push_back(&s);
    }
    std::sort(result.begin(),result.end(),[](const Schedule* a,const Schedule* b){
        if(a->next!=b->next) return a->next<b->next;
        return a->id<b->id;
    });
    return result;
}
}
j::object advance(State& state,int day) {
    if(day<state.day) return error("time_reversal");
    state.day=day;
    int attempted=0,paid=0;
    auto queue=due(state,day);
    for(auto* s:queue) {
        auto result=execute(state,*s);
        ++attempted;
        if(result.ok()) ++paid;
    }
    return {{"status","ok"},{"attempted",attempted},{"paid",paid},{"failed",attempted-paid}};
}
j::object inspect_schedule(const State& state,const string& id) {
    for(const auto& s:state.schedules) {
        if(s.id==id) return {{"id",id},{"next",s.next}};
    }
    return error("unknown_schedule");
}
}
