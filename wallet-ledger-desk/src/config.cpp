#include "wallet.hpp"
namespace wallet {
namespace {
Schedule parse_schedule(const j::object& obj) {
    return {str(obj,"id"),str(obj,"from"),str(obj,"to"),num(obj,"amount"),
            static_cast<int>(num(obj,"next")),static_cast<int>(num(obj,"interval"))};
}
}
State load_config(const j::object& config) {
    State state;
    state.fee = num(config,"fee");
    state.page_limit = static_cast<int>(num(config,"page_limit"));
    for (const auto& value : config.at("wallets").as_array()) {
        const auto& w = value.as_object();
        state.wallets.emplace(str(w,"id"),num(w,"opening"));
    }
    for (const auto& value : config.at("schedules").as_array()) {
        state.schedules.push_back(parse_schedule(value.as_object()));
    }
    return state;
}
}
