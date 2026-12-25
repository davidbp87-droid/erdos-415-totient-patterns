#!/usr/bin/env python3
"""Independent check: brute-force phi patterns to 100000; verify every
first-occurrence witness for k=4,5 in census.log by factoring phi directly."""
import re,sys
from math import gcd
def phi_factor(n):
    r=n;x=n;p=2
    while p*p<=x:
        if x%p==0:
            while x%p==0:x//=p
            r-=r//p
        p+=1 if p==2 else 2
    if x>1:r-=r//x
    return r
N=100000
phi=list(range(N+1))
for i in range(2,N+1):
    if phi[i]==i:
        for j in range(i,N+1,i):phi[j]-=phi[j]//i
expect={3:6,4:18,5:44,6:112,7:324}
for k in range(3,8):
    pats=set()
    for s in range(1,N-k+2):
        w=phi[s:s+k]
        if len(set(w))==k:pats.add(tuple(sorted(range(k),key=lambda i:w[i])))
    assert len(pats)==expect[k],(k,len(pats))
    print(f"brute k={k} distinct<={N}: {len(pats)} OK")
    if k==3:
        first={}
        for s in range(1,N-k+2):
            w=phi[s:s+k]
            if len(set(w))==k:
                pat=tuple(sorted(range(k),key=lambda i:w[i]))
                first.setdefault(pat,s+k-1)
        print("k=3 all patterns by end position",max(first.values()),first)
        assert max(first.values())==315
log=open(sys.argv[1] if len(sys.argv)>1 else 'census.log').read()
assert 'checkpoint N=100000 distinct: k4=18/24 k5=44/120 k6=112/720 k7=324/5040' in log
checked=0
for m in re.finditer(r'pattern k=([45]) (\d+) first_end=(\d+) first_start=(\d+)',log):
    k,pat,end,start=int(m.group(1)),m.group(2),int(m.group(3)),int(m.group(4))
    assert end-start==k-1
    w=[phi_factor(start+i) for i in range(k)]
    ranks=tuple(sum(1 for u in w if u<v) for v in w)
    assert ''.join(map(str,ranks))==pat,(pat,w,ranks)
    checked+=1
print(f"witnesses k=4,5 verified by direct phi factorisation: {checked}")
missing4=re.findall(r'pattern k=4 (\d+) MISSING',log)
print("missing k=4 patterns at N=2e8:",missing4)
assert missing4==[]
late={p:int(e) for p,e in re.findall(r'pattern k=4 (\d+) first_end=(\d+)',log)}
six=['0132','0231','1032','1320','2301','2310']  # missing up to 2e6 (prior report)
assert all(late[p]>2000000 for p in six),late
assert max(late.values())==late['2310']==185910725
print("six late k=4 patterns first ends:",{p:late[p] for p in six})
print("PASS")
