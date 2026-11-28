"""Independent exact permutation count and rank bound. Standard-library Python 3."""
from collections import Counter
from functools import cache
from fractions import Fraction as F
from math import comb, factorial
import argparse, json
from pathlib import Path

K = 10609
def partitions(n, length, minimum):
    if length == 1:
        if n >= minimum: yield (n,)
        return
    for v in range(minimum, n // length + 1):
        for tail in partitions(n - v, length - 1, v):
            yield (v,) + tail

@cache
def interior_product(parts):
    """Coefficient vector for product ((1+x)^a-1-x^a), with low-order zeros omitted."""
    if not parts: return (1,)
    head, size = parts[:-1], parts[-1]
    p = interior_product(head)
    coeff = [comb(size,j) for j in range(1,size)]
    out = [0] * (len(p) + len(coeff) - 1)
    for j,v in enumerate(coeff):
        for i,u in enumerate(p): out[i+j] += v*u
    return tuple(out)

@cache
def factorial_weights(n):
    return tuple(factorial(i)*factorial(n-1-i) for i in range(n))

def separated_count(parts):
    """Number of permutations for which some class ends before some other class starts."""
    n = sum(parts)
    w = factorial_weights(n)
    intersect_count = 0
    for size, count in Counter(parts).items():
        q = list(parts)
        q.remove(size)
        p = interior_product(tuple(q))
        intersect_count += count * size * sum(a*b for a,b in zip(p,w[len(q):]))
    return factorial(n) - intersect_count

def bounds(n):
    nfac = factorial(n)
    points = {}
    minimum = nfac
    minparts = None
    nparts = 0
    for a in partitions(n,6,6):
        nparts += 1
        x = separated_count(a)
        y = 6*sum(v*v for v in a) - n*n  # six times the squared deviation sum
        if x < minimum: minimum, minparts = x, a
        points[x] = max(points.get(x,-1),y)
    # x is the separation count and y is 6V. Remove dominated points, then form upper convex hull.
    frontier = []
    for x,y in sorted(points.items()):
        if frontier and y <= frontier[-1][1]: continue
        while len(frontier) >= 2:
            a,b=frontier[-2:]
            if (b[1]-a[1])*(x-b[0]) > (y-b[1])*(b[0]-a[0]): break
            frontier.pop()
        frontier.append((x,y))
    limit = F(nfac,K-1)
    if frontier[0][0] > limit: b = None
    else:
        b = F(frontier[-1][1],6)
        for (x0,y0),(x1,y1) in zip(frontier,frontier[1:]):
            if x0 <= limit <= x1:
                b = (y0+(limit-x0)*F(y1-y0,x1-x0))/6
                break
    return {'n':n,'partitions':nparts,'min_probability':str(F(minimum,nfac)),'min_parts':minparts,'capacity':nfac//minimum,'B':None if b is None else str(b)}

def rank_check(N,t,allb):
    t=F(t)
    best=None
    count=0
    for n in partitions(N,6,63):
        count+=1
        local=None
        for m in range(2,7):
            a=n[:m]
            s=sum(a); sq=sum(x*x for x in a)
            tr=F((m-1)*s,m)
            diag=F((m-2)*sq,m)+F(s*s,m*m)
            gap=F(K,K-1)*(2*t*tr-t*t)/N-diag/(K-1)-sum(allb[i] for i in a)
            if local is None or gap>local[0]: local=(gap,m)
        if best is None or local[0] < best[0]: best=(local[0],n,local[1])
    return {'N':N,'t':str(t),'profiles':count,'min_gap':str(best[0]),'gap_decimal':float(best[0]),'critical_profile':best[1],'m':best[2]}

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('--max-n',type=int,default=87)
    args.add_argument('--table',default='bounds.json')
    args.add_argument('--use-table',action='store_true')
    args.add_argument('--N',type=int,default=402)
    args.add_argument('--t',default='230')
    opt=args.parse_args()
    if opt.use_table:
        table=json.loads(Path(opt.table).read_text())
    else:
        table=[]
        for n in range(62,opt.max_n+1):
            row=bounds(n);table.append(row)
            print('n',n,'minimum-profile',row['min_parts'],'capacity',row['capacity'],'B',float(F(row['B'])) if row['B'] else None,flush=True)
            interior_product.cache_clear()
        Path(opt.table).write_text(json.dumps(table,indent=2)+'\n')
    bs={r['n']:F(r['B']) for r in table if r['B']}
    assert table[0]['n']==62 and table[0]['capacity'] < K-1
    print(rank_check(opt.N,opt.t,bs),flush=True)
