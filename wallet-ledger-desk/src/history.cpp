#include "wallet.hpp"
namespace wallet {
namespace {
using Rows = std::vector<const Entry*>;
Rows collect(const State& s,const string& id) {
    Rows rows;
    for (auto it=s.entries.rbegin();it!=s.entries.rend();++it) {
        if (it->from==id || it->to==id) rows.push_back(&*it);
    }
    return rows;
}
Rows slice(const Rows& rows,int page,int size) {
    auto start = static_cast<std::int64_t>(page-1)*size;
    if (start>=static_cast<std::int64_t>(rows.size())) return {};
    auto end=std::min(start+size,static_cast<std::int64_t>(rows.size()));
    return Rows(rows.begin()+start,rows.begin()+end);
}
void restrict_kind(Rows& rows,const string& kind) {
    if (kind.empty()) return;
    rows.erase(std::remove_if(rows.begin(),rows.end(),[&](const Entry* e){
        return e->kind!=kind;
    }),rows.end());
}
}
j::object history(const State& s,HistoryQuery q) {
    if (!known(s,q.wallet)) return error("unknown_wallet");
    q.size=std::min(q.size,s.page_limit);
    auto rows=collect(s,q.wallet);
    int total=static_cast<int>(rows.size());
    auto page=slice(rows,q.page,q.size);
    restrict_kind(page,q.kind);
    j::array results;
    for (auto entry:page) results.push_back(entry->json());
    return {{"total",total},{"page",q.page},{"size",q.size},{"results",results}};
}
}
