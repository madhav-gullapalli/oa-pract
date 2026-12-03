#include "desk.hpp"

namespace desk {
string validate(const Parcel& p) {
    if (p.id.empty() || p.customer.empty() || p.zone.empty()) {
        return "invalid_parcel";
    }
    if (p.grams <= 0 || p.grams >= 20000) {
        return "invalid_weight";
    }
    if (p.service != "standard" && p.service != "express") {
        return "invalid_service";
    }
    return "";
}

bool supports(const Route& r, const Parcel& p) {
    if (!r.enabled || r.zone != p.zone) return false;
    if (p.grams > r.max_parcel) return false;
    if (r.excluded_customers.count(p.customer)) return false;
    if (p.service == "express" && !r.express) return false;
    if (p.fragile && !r.fragile) return false;
    return true;
}
}
