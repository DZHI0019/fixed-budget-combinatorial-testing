"""Exact independent replay. Floats only choose a candidate; every profile must pass Fraction check."""
from fractions import Fraction as F
from itertools import combinations_with_replacement,permutations
from collections import Counter
from math import factorial
from pathlib import Path
import json
from lower_bound import partitions, separated_count, K

def brute(parts):
    labels=[]
    for i,p in enumerate(parts): labels.extend([i]*p)
    cnt=0
    for order in permutations(range(len(labels))):
        seq=[labels[x] for x in order]
        first=[seq.index(i) for i in range(len(parts))]
        last=[len(seq)-1-seq[::-1].index(i) for i in range(len(parts))]
        cnt+=min(last)<max(first)
    return cnt

def certified_gap(n,b,w,N,t):
    s=sum(w)
    tr=sum(n[i]*(w[i]-F(w[i]*w[i],s)) for i in range(6))/4
    diag=F(sum(n[i]*n[j]*(s*w[i]*(i==j)-w[i]*w[j])**2 for i in range(6) for j in range(6)),16*s*s)
    return F(K,K-1)*(2*t*tr-t*t)/N-diag/(K-1)-sum(F(z,4)*b[a] for z,a in zip(w,n))

def main():
    for p in [(2,2),(2,3),(2,2,2),(2,2,3),(2,3,3)]:
        assert brute(p)==separated_count(p)
    table=json.loads((Path(__file__).parent/'bounds.json').read_text())
    b={r['n']:F(r['B']) for r in table if r['B']}
    assert table[0]['capacity']==9024<K-1
    N,t=403,241
    weights=[(4,4)+tuple(reversed(z)) for z in combinations_with_replacement(range(5),4)]
    nd=0
    worst=None
    assignments=Counter()
    for n in partitions(N,6,63):
        nd+=1
        # Fraction calculations alone determine the largest gap and its sign.
        v,w=max((certified_gap(n,b,w,N,t),w) for w in weights)
        assert v>0
        assignments[w]+=1
        if worst is None or v<worst[0]:worst=v,n,w
    print('permutation direct enumeration fixtures: PASS')
    print('N, t, K, profiles, weight patterns',N,t,K,nd,len(weights))
    print('worst profile and weight*4',worst[1:])
    print('minimum strict margin',str(worst[0]))
    print('decimal presentation only',float(worst[0]))
    print('verified CAN(3,10609,6) >= 404')
if __name__=='__main__': main()
