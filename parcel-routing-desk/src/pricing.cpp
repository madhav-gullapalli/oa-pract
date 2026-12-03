#include "desk.hpp"

namespace desk {
int Quote::subtotal() const {
    return base + weight + service + handling;
}

int Quote::total(bool premium) const {
    int discount = premium ? base / 10 : 0;
    return subtotal() - discount;
}

Quote quote(const Route& route, const Parcel& parcel) {
    int kilograms = (parcel.grams + 999) / 1000;
    return {route.base, kilograms * route.per_kg,
            parcel.service == "express" ? 300 : 0,
            parcel.fragile ? 200 : 0};
}

int price(const Route& route, const Parcel& parcel, bool premium) {
    return quote(route, parcel).total(premium);
}

int refund(const Booking& booking) {
    if (booking.parcel.service == "express") return booking.charge * 80 / 100;
    return booking.charge;
}
}
