#include "desk.hpp"

namespace desk {
Booking* find_active(State& state, const string& id) {
    auto it = state.bookings.find(id);
    if (it == state.bookings.end() || !it->second.active) return nullptr;
    return &it->second;
}

bool seen(const State& state, const string& id) {
    auto it = state.bookings.find(id);
    return it != state.bookings.end() && it->second.active;
}

void record_booking(State& state, const Parcel& parcel, const Route& route, int cost) {
    state.bookings[parcel.id] = {parcel, route.id, cost, true};
    state.used[route.id] += parcel.grams;
}

void release_booking(State& state, Booking& booking) {
    state.used[booking.route] -= booking.parcel.grams;
    booking.active = false;
}
}
