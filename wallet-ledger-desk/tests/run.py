import json
import subprocess
import sys
import tempfile
from pathlib import Path

def cfg(a=1000,b=0,fee=10,schedules=(),limit=3):
    return dict(wallets=[dict(id='A',opening=a),dict(id='B',opening=b),dict(id='C',opening=0)],fee=fee,schedules=list(schedules),page_limit=limit)
def dep(ref,wallet='A',amount=100): return dict(type='deposit',ref=ref,wallet=wallet,amount=amount)
def tx(ref,amount=100,src='A',dst='B'): return dict(type='transfer',ref=ref,amount=amount,**{'from':src,'to':dst})
def bal(w): return dict(type='balance',wallet=w)
def balance(w,n): return dict(wallet=w,balance=n)
def ok(n): return dict(status='ok',seq=n)
def err(r): return dict(status='error',reason=r)
def hist(w,page=1,size=3,**kw): return dict(type='history',wallet=w,page=page,size=size,**kw)
def entry(n,ref,kind,src,dst,amount,fee=0): return dict(seq=n,ref=ref,kind=kind,**{'from':src,'to':dst},amount=amount,fee=fee)
def page(total,p,s,rows): return dict(total=total,page=p,size=s,results=rows)
def sch(id,src,dst,amount,next,interval): return dict(id=id,**{'from':src,'to':dst},amount=amount,next=next,interval=interval)
def advance(day): return dict(type='advance',day=day)
def advanced(n,p): return dict(status='ok',attempted=n,paid=p,failed=n-p)
def inspect(id): return dict(type='schedule',id=id)

cases=[
('Transfer settlement',cfg(a=105),
 [tx('r'),bal('A'),bal('B'),dep('d',amount=5),tx('r'),tx('r',src='X'),bal('A'),bal('B')],
 [err('insufficient_funds'),balance('A',105),balance('B',0),ok(1),ok(2),err('duplicate_ref'),balance('A',0),balance('B',100)]),
('Balance lifecycle',cfg(),
 [bal('A'),bal('B'),dep('d'),tx('t',200),bal('A'),bal('B'),tx('u',50,src='B',dst='C'),bal('B'),bal('C')],
 [balance('A',1000),balance('B',0),ok(1),ok(2),balance('A',890),balance('B',200),ok(3),balance('B',140),balance('C',50)]),
('Filtered history',cfg(fee=0),
 [dep('d1'),tx('t1'),dep('d2'),tx('t2'),dep('d3'),hist('A',1,2,kind='deposit'),hist('A',2,2,kind='deposit'),hist('A',4,2,kind='deposit')],
 [ok(1),ok(2),ok(3),ok(4),ok(5),page(3,1,2,[entry(5,'d3','deposit','','A',100),entry(3,'d2','deposit','','A',100)]),page(3,2,2,[entry(1,'d1','deposit','','A',100)]),page(3,4,2,[])]),
('History request contract',cfg(fee=0),
 [dep('d'),tx('t'),hist('B',1,99),hist('A',2,1),hist('X')],
 [ok(1),ok(2),page(1,1,3,[entry(2,'t','transfer','A','B',100)]),page(2,2,1,[entry(1,'d','deposit','','A',100)]),err('unknown_wallet')]),
('Recurring schedule execution',cfg(a=70,fee=0,schedules=[sch('Z','A','B',40,1,2),sch('A','A','C',30,1,3),sch('B','B','A',20,2,2)]),
 [advance(5),inspect('A'),inspect('B'),inspect('Z'),bal('A'),bal('B'),bal('C'),advance(4),advance(5)],
 [advanced(7,5),dict(id='A',next=7),dict(id='B',next=6),dict(id='Z',next=7),balance('A',0),balance('B',40),balance('C',30),err('time_reversal'),advanced(0,0)]),
('Input stream recovery',cfg(),
 [dep('d'), '   ', '{"type":', bal('A'),tx('t',200),bal('B')],
 [ok(1),err('malformed_event'),balance('A',1100),ok(2),balance('B',200)])
]

def main():
    exe=str(Path(sys.argv[1] if len(sys.argv)>1 else 'build/wallet').resolve())
    score=0
    with tempfile.TemporaryDirectory() as tmp:
        cp,ep=Path(tmp)/'config.json',Path(tmp)/'events.jsonl'
        for name,config,events,expected in cases:
            cp.write_text(json.dumps(config))
            ep.write_text(''.join((e if isinstance(e,str) else json.dumps(e))+'\n' for e in events))
            try:
                p=subprocess.run([exe,str(cp),str(ep)],capture_output=True,text=True,timeout=5)
                if p.stderr:
                    print(f'--- Debug output: {name} ---', flush=True)
                    print(p.stderr, end='' if p.stderr.endswith('\n') else '\n', flush=True)
                actual=[json.loads(line) for line in p.stdout.splitlines()]
                if p.returncode==0 and actual==expected:
                    print('PASS',name);score+=1;continue
                print('FAIL',name)
                for i,(a,b) in enumerate(zip(actual,expected),1):
                    if a!=b:
                        print('  Response',i,': expected',json.dumps(b),'got',json.dumps(a));break
                else:
                    print('  Expected',len(expected),'responses, got',len(actual),'exit',p.returncode)
            except Exception as e:
                print('FAIL',name,':',e)
    print(f'Score: {score}/{len(cases)}')
    return int(score!=len(cases))
if __name__=='__main__': sys.exit(main())
