#include <boost/json/src.hpp>
#include "desk.hpp"

namespace desk {
string str(const j::object& o, const char* k) {
    return string(o.at(k).as_string());
}

int num(const j::object& o, const char* k) {
    return static_cast<int>(o.at(k).as_int64());
}

int number_or(const j::object& o, const char* k, int fallback) {
    auto p = o.if_contains(k);
    return p ? static_cast<int>(p->as_int64()) : fallback;
}

bool flag(const j::object& o, const char* k) {
    auto p = o.if_contains(k);
    return p && p->as_bool();
}

std::set<string> string_set(const j::object& o, const char* k) {
    std::set<string> result;
    if (auto p = o.if_contains(k)) {
        for (auto& v : p->as_array()) {
            result.insert(string(v.as_string()));
        }
    }
    return result;
}

Parcel parse_parcel(const j::object& o) {
    return {str(o,"id"), str(o,"customer"), str(o,"zone"),
            str(o,"service"), num(o,"grams"), flag(o,"fragile")};
}

Route parse_route(const j::object& o) {
    Route route{str(o,"id"), str(o,"zone"), num(o,"capacity"),
                num(o,"base"), num(o,"per_kg"), flag(o,"express"),
                flag(o,"fragile")};
    route.max_parcel = number_or(o,"max_parcel",20000);
    route.excluded_customers = string_set(o,"excluded_customers");
    if (auto p = o.if_contains("enabled")) route.enabled = p->as_bool();
    return route;
}

State parse_state(const j::object& o) {
    State state;
    for (auto& value : o.at("routes").as_array()) {
        state.routes.push_back(parse_route(value.as_object()));
    }
    state.premium = string_set(o,"premium");
    return state;
}

j::object Result::json() const {
    j::object out{{"status",status}};
    if (!reason.empty()) out["reason"] = reason;
    if (!route.empty()) {
        out["route"] = route;
        out["charge"] = charge;
    }
    return out;
}
}
