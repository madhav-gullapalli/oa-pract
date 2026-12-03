#include "desk.hpp"
#include <algorithm>

namespace desk {
namespace {
struct Candidate {
    const Route* route;
    int charge;
};

vector<Candidate> candidates(const State& state, const Parcel& parcel) {
    vector<Candidate> out;
    for (const auto& route : state.routes) {
        if (!supports(route, parcel)) continue;
        if (available(state, route) <= parcel.grams) continue;
        out.push_back({&route, price(route, parcel, false)});
    }
    return out;
}

bool precedes(const Candidate& a, const Candidate& b) {
    if (a.charge != b.charge) return a.charge < b.charge;
    return a.route->id > b.route->id;
}
}

const Route* select_route(const State& state, const Parcel& parcel) {
    auto options = candidates(state, parcel);
    if (options.empty()) return nullptr;
    return std::min_element(options.begin(), options.end(), precedes)->route;
}
}
