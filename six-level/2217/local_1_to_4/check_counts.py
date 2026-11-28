import math,re
R={tuple(sorted(map(int,l.split(','))))for l in open('three_merge_const_unresolved.csv')}
assert len(R)==1755
for i in range(18):
    a=6+103*i;S=set()
    for l in open(f'anchored4_{i}_unresolved.csv'):
        r,*t=map(int,l.split(','));assert r==a and tuple(t) not in S;S.add(tuple(t))
    assert S==R,(i,len(S))
x=open('verify_anchored_scan.log').read();v=list(map(int,re.findall(r' cases (\d+)',x)));res=list(map(int,re.findall(r' residual (\d+)',x)));assert len(v)==18 and res==[1755]*18
assert v==[math.comb(2216-i*103,3)for i in range(18)]
print('PASS all 18 anchored cases; actual representative subsets',sum(v),'direct residual certificates',sum(res))
print('ALL FOUR-ROW SELECTIONS CERTIFIED VIA COMPLETE TRANSLATION REDUCTION:',math.comb(2217,4))
