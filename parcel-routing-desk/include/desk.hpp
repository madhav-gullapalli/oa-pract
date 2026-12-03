#pragma once
#include <boost/json.hpp>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <optional>

namespace desk {
namespace j = boost::json;
using std::string;
using std::vector;

struct Parcel {
    string id, customer, zone, service;
    int grams;
    bool fragile;
};

struct Route {
    string id, zone;
    int capacity, base, per_kg;
    bool express, fragile;
    int max_parcel = 20000;
    std::set<string> excluded_customers;
    bool enabled = true;
};

struct Booking {
    Parcel parcel;
    string route;
    int charge;
    bool active = true;
};

struct Result {
    string status, reason, route;
    int charge = 0;
    j::object json() const;
};

struct State {
    vector<Route> routes;
    std::map<string, Booking> bookings;
    std::map<string, int> used;
    std::map<string, int> credits;
    std::set<string> premium;
};

struct Quote {
    int base, weight, service, handling;
    int subtotal() const;
    int total(bool premium) const;
};

string str(const j::object&, const char*);
int num(const j::object&, const char*);
int number_or(const j::object&, const char*, int);
bool flag(const j::object&, const char*);
std::set<string> string_set(const j::object&, const char*);
Parcel parse_parcel(const j::object&);
Route parse_route(const j::object&);
State parse_state(const j::object&);
string validate(const Parcel&);
bool supports(const Route&, const Parcel&);
int available(const State&, const Route&);
const Route* select_route(const State&, const Parcel&);
Quote quote(const Route&, const Parcel&);
int price(const Route&, const Parcel&, bool premium);
int refund(const Booking&);
Booking* find_active(State&, const string&);
bool seen(const State&, const string&);
void record_booking(State&, const Parcel&, const Route&, int);
void release_booking(State&, Booking&);
void add_credit(State&, const string&, int);
std::map<string,int> customer_balances(const State&);
Result book(State&, const Parcel&);
Result cancel(State&, const string&);
j::object report(const State&);
j::object dispatch(State&, const j::object&);
j::object run(const j::object&);
}
