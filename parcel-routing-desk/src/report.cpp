#include "desk.hpp"

namespace desk {
j::object report(const State& state) {
    j::object remaining;
    for (const auto& route : state.routes) {
        remaining[route.id] = available(state, route);
    }
    j::object balances;
    for (const auto& entry : customer_balances(state)) {
        balances[entry.first] = entry.second;
    }
    return {{"remaining", remaining}, {"balances", balances}};
}
}
