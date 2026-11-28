"""Verify direct triangle certificates against the exact independently enumerated residual."""
import csv, gzip, hashlib, numpy as np
with gzip.open('test-plan.csv.gz','rb') as f:
    A=np.stack([np.frombuffer(l.rstrip(b'\r\n')[::2],dtype=np.uint8)-48 for l in f])
assert A.shape==(2217,10609) and A.max()==5
assert hashlib.sha256(A.tobytes()).hexdigest()=='be35148b13f2f01a041657717cab772bcb4a94b872b0d4d04a0cbed5eabd5d5b'
unresolved={tuple(map(int,l.split(','))) for l in open('three_merge_const_unresolved.csv')}
assert len(unresolved)==1755
found=set()
with open('triangle_residual_certificates.csv') as f:
    reader=csv.reader(f);next(reader)
    for line in reader:
        r,s,t,*cs=map(int,line);key=tuple(sorted((r,s,t)));assert key in unresolved and key not in found
        rows=(r,s,t);ws=[cs[i:i+3] for i in (0,3,6)]
        for rr,c in zip(rows,ws):
            assert 0<=rr<2217 and len(set(c))==3 and all(0<=x<10609 for x in c)
            assert np.flatnonzero(np.all(A[:,c]==A[rr,c],axis=1)).tolist()==[rr]
        for i,j in ((0,1),(0,2),(1,2)):
            assert any(A[rows[i],c]!=A[rows[j],c] for c in set(ws[i])&set(ws[j]))
        found.add(key)
assert found==unresolved
print('PASS ALL',len(found),'residual deletion triples have three directly verified pairwise incompatible exclusive interactions.')
