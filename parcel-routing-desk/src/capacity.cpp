#include "desk.hpp"
namespace desk {
int available(const State& s,const Route& r){
    auto it=s.used.find(r.id);
    return r.capacity-(it==s.used.end()?0:it->second);
}
}
