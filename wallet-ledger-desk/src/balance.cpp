#include "wallet.hpp"
namespace wallet {
Money current_balance(State& s,const string& id) {
    auto cached = s.balance_cache.find(id);
    if (cached != s.balance_cache.end()) return cached->second;
    Money amount = s.wallets.at(id);
    s.balance_cache.emplace(id,amount);
    return amount;
}
void change_balance(State& s,const string& id,Money delta) {
    s.wallets.at(id) += delta;
}
j::object balance(State& s,const string& id) {
    if (!known(s,id)) return error("unknown_wallet");
    return {{"wallet",id},{"balance",current_balance(s,id)}};
}
}
