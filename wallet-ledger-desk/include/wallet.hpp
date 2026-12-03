#pragma once
#include <boost/json.hpp>
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>
namespace wallet {
namespace j = boost::json;
using Money = std::int64_t;
using std::string;
struct Entry {
    int seq;
    string ref, kind, from, to;
    Money amount, fee;
    j::object json() const;
};
struct Schedule {
    string id, from, to;
    Money amount;
    int next, interval;
};
struct State {
    std::map<string, Money> wallets;
    std::map<string, Money> balance_cache;
    std::vector<Entry> entries;
    std::set<string> references;
    std::vector<Schedule> schedules;
    Money fee = 0;
    int day = 0, page_limit = 20;
};
struct Outcome {
    string reason;
    int seq = 0;
    bool ok() const { return reason.empty(); }
    j::object json() const;
};
struct HistoryQuery {
    string wallet, kind;
    int page, size;
};
string str(const j::object&, const char*);
Money num(const j::object&, const char*);
string optional_string(const j::object&, const char*);
State load_config(const j::object&);
bool known(const State&, const string&);
Money current_balance(State&, const string&);
void change_balance(State&, const string&, Money);
Outcome append(State&, const string&, const string&, const string&, const string&, Money, Money);
Outcome deposit(State&, const string&, const string&, Money);
Outcome transfer(State&, const string&, const string&, const string&, Money);
j::object balance(State&, const string&);
j::object history(const State&, HistoryQuery);
j::object advance(State&, int);
j::object inspect_schedule(const State&, const string&);
j::object dispatch(State&, const j::object&);
j::object error(const string&);
}
