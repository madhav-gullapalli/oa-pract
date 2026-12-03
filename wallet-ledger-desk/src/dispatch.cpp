#include "wallet.hpp"
namespace wallet {
namespace {
HistoryQuery history_query(const j::object& event) {
    return {str(event,"wallet"),str(event,"kind"),
            static_cast<int>(num(event,"page")),static_cast<int>(num(event,"size"))};
}
}
j::object dispatch(State& s,const j::object& e) {
    auto type=str(e,"type");
    if(type=="deposit") return deposit(s,str(e,"ref"),str(e,"wallet"),num(e,"amount")).json();
    if(type=="transfer") return transfer(s,str(e,"ref"),str(e,"from"),str(e,"to"),num(e,"amount")).json();
    if(type=="balance") return balance(s,str(e,"wallet"));
    if(type=="advance") return advance(s,static_cast<int>(num(e,"day")));
    if(type=="schedule") return inspect_schedule(s,str(e,"id"));
    if(type=="history") return history(s,history_query(e));
    return error("unknown_event");
}
}
