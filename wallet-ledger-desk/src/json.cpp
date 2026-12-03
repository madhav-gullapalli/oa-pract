#include <boost/json/src.hpp>
#include "wallet.hpp"
namespace wallet {
string str(const j::object& o, const char* key) {
    return string(o.at(key).as_string());
}
Money num(const j::object& o, const char* key) {
    return o.at(key).as_int64();
}
string optional_string(const j::object& o, const char* key) {
    auto value = o.if_contains(key);
    return value ? string(value->as_string()) : "";
}
j::object error(const string& reason) {
    return {{"status","error"},{"reason",reason}};
}
j::object Outcome::json() const {
    if (!ok()) return error(reason);
    return {{"status","ok"},{"seq",seq}};
}
j::object Entry::json() const {
    return {{"seq",seq},{"ref",ref},{"kind",kind},{"from",from},{"to",to},
            {"amount",amount},{"fee",fee}};
}
}
