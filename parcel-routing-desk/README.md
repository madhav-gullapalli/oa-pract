# Parcel Routing Desk — Software Diagnostics

**Time limit: 60 minutes** | C++17 | Six equally weighted graded scenarios

Original mock assessment, not an official Amazon or HackerRank question.

## Task

Parcel Routing Desk is a backend utility for a shipping company. It accepts a JSON document containing delivery routes, premium customer IDs, and an ordered sequence of events. The existing implementation compiles, but several customer workflows produce incorrect output. Repair the implementation to match the requirements below. Preserve the public interface, JSON schema, and tests. You may edit any application source or header. No new features are required.

## Build and run

Requires a C++17 compiler, CMake 3.16+, Python 3, and Boost.JSON headers (Boost 1.75+). On Ubuntu, install g++ cmake python3 libboost-json-dev if needed; on macOS, brew install boost cmake. Boost.JSON is compiled into the executable.

```sh
cmake -S . -B build
cmake --build build -j
./build/parcel data/sample.json
python3 tests/run.py ./build/parcel
```

The executable reads a named JSON file or stdin. It writes a single JSON object to stdout. The test runner checks structural JSON equality. Complete setup before starting the timer. The sample is ungraded. Each graded scenario is worth one point; all assertions in a scenario must pass.

## Input schema

All documents are well-formed and all required fields exist. Route IDs are unique. Prices are nonnegative integer cents; capacities and weights are integer grams. Values are small enough to avoid integer overflow. Optional booleans default to false; the optional premium array defaults to empty.

- routes: array of objects with id, zone, capacity, base, per_kg, and optional boolean express, fragile. Optional enabled defaults to true; optional max_parcel defaults to 20000; optional excluded_customers is an array of customer IDs (defaults to empty).
- premium: array of customer IDs eligible for discounts.
- events: array of events, processed in order, sharing state within a document only.
- A booking event has type "book" and a parcel object with id, customer, zone, service, grams, and optional fragile.
- A cancellation event has type "cancel" and id (parcel ID).
- A report event has type "report".
- An unrecognized event type is rejected with unknown_event.

## Booking rules

Evaluate in this exact order:

1. Reject if any of parcel ID, customer ID or zone is empty (invalid_parcel).
2. Reject unless weight is between 1 and 20,000 grams inclusive (invalid_weight).
3. Reject unless service is standard or express (invalid_service).
4. Reject a parcel ID previously accepted in this document (duplicate_id), even if subsequently cancelled. Rejected bookings do not reserve an ID.
5. Select an eligible route. Reject with no_route if none exists.

A route is eligible when it is enabled, its zone matches, the parcel does not exceed its max_parcel, its customer is not in excluded_customers, it supports express if the parcel is express, it supports fragile if the parcel is fragile, and its remaining capacity is at least the parcel weight. An ordinary parcel may use a route with additional capabilities. Capacity is measured in grams; only active bookings consume capacity.

Choose the eligible route with the lowest undiscounted charge. Break equal-price ties by lexicographically smallest route ID, regardless of input order. Apply any customer discount only after selecting the route.

## Pricing

The undiscounted charge is the route base price plus per_kg times the weight rounded up to whole kilograms. Add 300 cents for express service and 200 cents for fragile handling. Premium customers receive a discount of 10% of the entire undiscounted charge, rounded down to integer cents; subtract that discount from the charge. There are no other charges.

An accepted booking consumes its full weight on the chosen route and records its actual charge. Rejections never change state.

## Cancellation and reports

Only active bookings may be cancelled; otherwise return not_active. A successful cancellation releases all of its weight immediately, marks the booking inactive forever, and grants a credit to its original customer. Standard service receives a full refund. Express service receives 80% of the amount actually charged, rounded down. Multiple refunds for the same customer accumulate.

A report contains remaining (every route ID mapped to remaining capacity) and balances (each customer with at least one accepted booking mapped to the sum of their original charges minus all their refunds). Include zero balances. Reports are read-only snapshots and do not reset state. A customer whose bookings were all rejected is not included.

## Output schema

Return { "results": [...], "summary": {...} }. Results are in event order; summary is a final report.

Accepted: {"status":"accepted","route":"R1","charge":450}

Cancelled: {"status":"cancelled","route":"R1","charge":450} (charge here is the refunded amount.)

Rejected: {"status":"rejected","reason":"no_route"}

Report: {"remaining":{"R1":2000},"balances":{"alice":450}}

## Sample

data/sample.json is a basic single-booking example. Its correct output is in data/sample.expected.json. It is not included in the score. The six graded scenarios cover different workflows; their descriptions and failing output are visible in the runner. Do not change the runner or its expectations to increase your score.
