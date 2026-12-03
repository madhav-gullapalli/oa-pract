#include "wallet.hpp"
namespace wallet {
namespace {
struct TransferPlan {
    string sender, recipient;
    Money amount, fee;
};
Outcome validate(State& s,const string& ref,const TransferPlan& p) {
    if (s.references.count(ref)) return {"duplicate_ref"};
    if (!known(s,p.sender) || !known(s,p.recipient)) return {"unknown_wallet"};
    if (p.sender == p.recipient) return {"same_wallet"};
    if (current_balance(s,p.sender) < p.amount) return {"insufficient_funds"};
    return {};
}
bool settle(State& s,const TransferPlan& p) {
    change_balance(s,p.sender,-p.amount);
    if (current_balance(s,p.sender) < p.fee) return false;
    change_balance(s,p.sender,-p.fee);
    change_balance(s,p.recipient,p.amount);
    return true;
}
}
Outcome transfer(State& s,const string& ref,const string& from,const string& to,Money amount) {
    TransferPlan plan{from,to,amount,s.fee};
    auto result = validate(s,ref,plan);
    if (!result.ok()) return result;
    if (!settle(s,plan)) return {"insufficient_funds"};
    return append(s,ref,"transfer",from,to,amount,plan.fee);
}
}
