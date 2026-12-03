#include "desk.hpp"

namespace desk {
void add_credit(State& state, const string& customer, int amount) {
    state.credits[customer] = amount;
}

std::map<string,int> customer_balances(const State& state) {
    std::map<string,int> balances;
    for (const auto& entry : state.bookings) {
        const auto& booking = entry.second;
        balances[booking.parcel.customer] += booking.charge;
    }
    for (const auto& entry : state.credits) {
        balances[entry.first] -= entry.second;
    }
    return balances;
}
}
