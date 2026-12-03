# Wallet Ledger Desk — C++17 debugging assessment

**Time limit: 60 minutes. Six equally weighted integration scenarios.**

Original practice challenge, not an official Amazon question. The application is a small digital wallet ledger with recurring payments, transaction history and cached balance reports. Repair existing implementation defects; do not modify tests, input format, or output contract. Some defects require additional logic, not just comparison changes.

## Setup (before timing)
Requires C++17, CMake, Python 3, Boost.JSON headers (Boost >=1.75). Ubuntu: install g++ cmake python3 libboost-json-dev. macOS: brew install boost cmake.
```sh
cmake -S . -B build
cmake --build build -j
python3 tests/run.py ./build/wallet
./build/wallet data/config.json data/events.jsonl
```

## Inputs
The executable receives a configuration JSON file and a JSONL event file. Each nonblank event line is one JSON object; whitespace-only lines are ignored. A malformed JSON line produces an error result (reason malformed_event) and processing continues. Inputs otherwise follow the schema below. All monetary amounts are positive integer cents; arithmetic fits signed 64-bit. Days are nonnegative integers. Wallet IDs and references are nonempty strings.

Config:
- wallets: array of {id, opening}; IDs unique; opening >= 0.
- fee: flat fee in cents charged to the sender on a successful transfer, >= 0.
- schedules: array of {id, from, to, amount, next, interval}; unique schedule IDs, interval >= 1; all referenced wallets exist and differ. next is the first due day.
- page_limit: maximum history page size, >= 1.

Events:
- transfer: {type, ref, from, to, amount}
- deposit: {type, ref, wallet, amount}
- advance: {type, day}
- balance: {type, wallet}
- history: {type, wallet, page, size, kind?}; page and size are positive; kind if present is deposit or transfer.
- schedule: {type, id} (inspect the next due day)

## Ledger rules
Transfer and deposit references share one global namespace, including generated recurring references. Successful operations reserve their reference forever. Rejected operations do not. A repeat of a successful reference returns duplicate_ref before any other validation.

For a transfer: reject unknown_wallet if either wallet is unknown; then same_wallet if both IDs match; then insufficient_funds if the sender cannot cover amount plus fee. A successful transfer debits amount plus fee and credits amount; fees leave the system. There must be no partial state change on rejection. Deposit rejects unknown_wallet. Successful operations append exactly one ledger entry in event execution order, with increasing sequence numbers starting at 1. Deposit fee is zero, from is the empty string. Entries store positive amounts, including the original amount of a transfer (not amount plus fee).

Transfer/deposit success: {"status":"ok","seq":1}. Failure: {"status":"error","reason":"..."}.
Balance: {"wallet":"A","balance":123}; unknown wallet gives unknown_wallet.
A balance always reflects all committed activity, even after prior balance reads have cached values.

## Recurring payments
The current day starts at zero. An advance below the current day returns time_reversal without making changes. Otherwise set current day to the supplied day and process every occurrence due on or before that day. Order occurrences globally by due day ascending, then schedule ID ascending. For each attempt, use the normal transfer rules and reference schedule:<id>:<due day>. An unsuccessful occurrence is counted as failed, not retried, and does not prevent later occurrences. Move each schedule's next day forward by interval for every attempt. No processing occurs except on advance events, including advance to day zero.
Advance returns {"status":"ok","attempted":N,"paid":N,"failed":N}.
Schedule inspection returns {"id":"S","next":7}; unknown schedule returns unknown_schedule.

## History
History includes every entry in which the requested wallet is the sender or recipient. Optional kind filters entries by type. Sort by descending sequence (newest first). Apply all filters before computing total and paging. Page is one-based. Size above page_limit is clamped to page_limit. Out-of-range page gives an empty results array with the original total. Unknown wallet returns unknown_wallet.
Response: {"total":N,"page":P,"size":S,"results":[{"seq":1,"ref":"r","kind":"transfer","from":"A","to":"B","amount":100,"fee":5}]}.
No history query changes ledger state.

## Output
One JSON object per nonblank event line, in input order, including malformed JSON errors. No additional stdout output. Unknown event types return unknown_event. Tests compare parsed JSON objects, not formatting.

## Scoring
Each of the six scenarios is all-or-nothing. Test runner reports the first incorrect response per scenario. No solution or bug-location hints are included. Setup time is not part of the 60 minutes.
