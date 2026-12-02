"""Independent checks of the recorded program output (Python 3, stdlib only)."""
from pathlib import Path
import re

root = Path(__file__).resolve().parents[1]
for config in ('Debug', 'Release'):
    text = (root/'lab1/results'/f'benchmark-{config}.txt').read_text(encoding='utf-8-sig')
    assert text.count('Checksums: 36288000000000 36288000000000') == 3
    text = (root/'lab2/results'/f'lab2-{config}.txt').read_text(encoding='utf-8-sig')
    rows = re.findall(r'^(t[123]): ([\d.]+); iterations=(\d+); wall=([\d.]+) s$', text, re.M)
    assert len(rows) == 9
    for start in range(0,9,3):
        assert {r[0] for r in rows[start:start+3]} == {'t1','t2','t3'}
    for name,value,iterations,wall in rows:
        assert abs(float(value)-int(iterations)*1e-9) < 1e-8
        assert float(wall) >= 1.0
    text = (root/'lab3/results'/f'examples-{config}.txt').read_text(encoding='utf-8-sig')
    steps=[]
    cases=[]
    for line in text.splitlines():
        if line.startswith(('Bob:', 'Tom:')): steps.append(line)
        elif line.startswith('RESULT'):
            n,b,t,d,left,total=map(int,re.findall(r'=(\d+)',line))
            assert (b,t,d,left,total) == (n//2,n//2,n%2,0,n)
            assert line.endswith('PASS') and len(steps)==2*(n//2)
            for k,step in enumerate(steps,1):
                thief='Bob' if k%2 else 'Tom'
                assert step.startswith(thief+':')
                own,comp,bob,tom,remaining=map(int,re.findall(r'=(\d+)',step))
                assert (bob,tom,remaining)==((k+1)//2,k//2,n-k)
                assert (own,comp)==((bob,tom) if thief=='Bob' else (tom,bob))
            steps=[]
            cases.append(n)
    assert not steps and cases==[0,1,2,5,100,101]
print('PASS: Debug and Release logs, factorial checksums, thread results, every coin step')
