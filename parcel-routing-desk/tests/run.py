#!/usr/bin/env python3
"""Six independent integration scenarios, scored all-or-nothing."""
import json
import subprocess
import sys
from pathlib import Path


def route(id='R1', capacity=10000, base=250, per_kg=100, **kw):
    return dict(id=id, zone='N', capacity=capacity, base=base, per_kg=per_kg, **kw)


def book(id='P1', grams=1000, customer='alice', service='standard', **kw):
    return dict(type='book', parcel=dict(id=id, grams=grams, customer=customer,
                service=service, zone='N', **kw))


def cancel(id='P1'):
    return dict(type='cancel', id=id)


def accepted(charge=350, route='R1'):
    return dict(status='accepted', route=route, charge=charge)


def cancelled(charge=350, route='R1'):
    return dict(status='cancelled', route=route, charge=charge)


def rejected(reason):
    return dict(status='rejected', reason=reason)


def report(remaining, balances):
    return dict(remaining=remaining, balances=balances)


def case(name, routes, events, results, summary, premium=()):
    return name, dict(routes=routes, events=events, premium=list(premium)), dict(results=results, summary=summary)


CASES = [
    case('Large parcel and invalid input', [route(capacity=30000)],
         [book('a', 0), book('b', 20001), book('c', 20000), book('d', 1, service='overnight')],
         [rejected('invalid_weight'), rejected('invalid_weight'), accepted(2250), rejected('invalid_service')],
         report({'R1':10000}, {'alice':2250})),
    case('Capacity exhaustion and recovery', [route(capacity=2000)],
         [book('a', 1000), book('b', 1000), book('c', 1), cancel('a'), book('d', 500)],
         [accepted(), accepted(), rejected('no_route'), cancelled(), accepted()],
         report({'R1':500}, {'alice':700})),
    case('Route compatibility and equal quote',
         [route('Z', express=True, fragile=True), route('A', express=True, fragile=True), route('B', base=1), route('C', base=0, enabled=False), route('D', base=0, max_parcel=999), route('E', base=0, excluded_customers=['alice','bob'])],
         [book('a', service='express', fragile=True), book('b', customer='bob')],
         [accepted(850,'A'), accepted(101,'B')],
         report({'Z':10000,'A':9000,'B':9000,'C':10000,'D':10000,'E':10000}, {'alice':850,'bob':101})),
    case('Premium customer and express refund', [route(base=255, express=True, fragile=True)],
         [book('a', 1001, service='express', fragile=True), cancel('a'), book('b', 1, customer='bob')],
         [accepted(860), cancelled(688), accepted(355)],
         report({'R1':9999}, {'alice':172,'bob':355}), premium=['alice']),
    case('Repeated parcel IDs and rejected retry', [route()],
         [book('a',0), book('a'), book('a'), cancel('a'), book('a'), cancel('a'), book('b')],
         [rejected('invalid_weight'), accepted(), rejected('duplicate_id'), cancelled(), rejected('duplicate_id'), rejected('not_active'), accepted()],
         report({'R1':9000}, {'alice':350})),
    case('Multiple customer credits and snapshots', [route(express=True)],
         [book('a'), book('b', 2000, service='express'), cancel('a'), {'type':'report'}, cancel('b'), book('c', customer='bob'), {'type':'report'}],
         [accepted(), accepted(750), cancelled(), report({'R1':8000},{'alice':750}), cancelled(600), accepted(), report({'R1':9000},{'alice':150,'bob':350})],
         report({'R1':9000},{'alice':150,'bob':350})),
]


def main():
    exe = str(Path(sys.argv[1] if len(sys.argv)>1 else 'build/parcel').resolve())
    score = 0
    for i, (name, payload, expected) in enumerate(CASES, 1):
        try:
            proc = subprocess.run([exe], input=json.dumps(payload), text=True, capture_output=True, timeout=5)
            if proc.returncode:
                raise RuntimeError(proc.stderr.strip())
            actual = json.loads(proc.stdout)
            if actual == expected:
                print(f'PASS {i}: {name}')
                score += 1
                continue
            print(f'FAIL {i}: {name}')
            for idx, (a, b) in enumerate(zip(actual.get('results', []), expected['results'])):
                if a != b:
                    print(f'  Event {idx + 1}: expected {json.dumps(b)}, got {json.dumps(a)}')
                    break
            else:
                print(f'  Expected summary: {json.dumps(expected["summary"])}')
                print(f'  Actual summary:   {json.dumps(actual.get("summary"))}')
        except Exception as exc:
            print(f'FAIL {i}: {name}: {exc}')
    print(f'\nScore: {score}/{len(CASES)}')
    return 0 if score == len(CASES) else 1


if __name__ == '__main__':
    sys.exit(main())
