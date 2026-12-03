#include "desk.hpp"

namespace desk {
j::object dispatch(State& state, const j::object& event) {
    auto type = str(event, "type");
    if (type == "book") {
        auto parcel = parse_parcel(event.at("parcel").as_object());
        return book(state, parcel).json();
    }
    if (type == "cancel") return cancel(state, str(event,"id")).json();
    if (type == "report") return report(state);
    return Result{"rejected", "unknown_event", ""}.json();
}

j::object run(const j::object& input) {
    auto state = parse_state(input);
    j::array results;
    const auto& events = input.at("events").as_array();
    results.reserve(events.size());
    for (const auto& value : events) {
        results.push_back(dispatch(state, value.as_object()));
    }
    return {{"results", results}, {"summary", report(state)}};
}
}
