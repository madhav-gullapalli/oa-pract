#include "desk.hpp"

namespace desk {
namespace {
Result reject(const string& reason) {
    return {"rejected", reason, ""};
}
}

Result book(State& state, const Parcel& parcel) {
    auto reason = validate(parcel);
    if (!reason.empty()) return reject(reason);
    if (seen(state, parcel.id)) return reject("duplicate_id");

    auto route = select_route(state, parcel);
    if (!route) return reject("no_route");

    bool premium = state.premium.count(parcel.customer) != 0;
    int cost = price(*route, parcel, premium);
    record_booking(state, parcel, *route, cost);
    return {"accepted", "", route->id, cost};
}

Result cancel(State& state, const string& id) {
    auto booking = find_active(state, id);
    if (!booking) return reject("not_active");

    int amount = refund(*booking);
    release_booking(state, *booking);
    add_credit(state, booking->parcel.customer, amount);
    return {"cancelled", "", booking->route, amount};
}
}
