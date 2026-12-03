#include "wallet.hpp"
namespace wallet {
bool known(const State& s, const string& id) {
    return s.wallets.find(id) != s.wallets.end();
}
Outcome append(State& s,const string& ref,const string& kind,const string& from,
               const string& to,Money amount,Money fee) {
    int seq = static_cast<int>(s.entries.size()) + 1;
    s.entries.push_back({seq,ref,kind,from,to,amount,fee});
    s.references.insert(ref);
    return {"",seq};
}
Outcome deposit(State& s,const string& ref,const string& id,Money amount) {
    if (s.references.count(ref)) return {"duplicate_ref"};
    if (!known(s,id)) return {"unknown_wallet"};
    change_balance(s,id,amount);
    return append(s,ref,"deposit","",id,amount,0);
}
}
