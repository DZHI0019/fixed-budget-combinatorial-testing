"""Verify each row has an exclusive triple assignment, from exported data only."""
import csv, gzip, hashlib, sys
import numpy as np
array_path=sys.argv[1] if len(sys.argv)>1 else 'test-plan.csv.gz'
witness_path=sys.argv[2] if len(sys.argv)>2 else 'private_witnesses.csv'
rows=[]
with gzip.open(array_path,'rb') as f:
    for line in f:
        line=line.rstrip(b'\r\n')
        if len(line)!=21217 or line[1::2]!=b','*10608 or not set(line[::2])<=set(b'012345'):
            raise ValueError('Malformed row')
        rows.append(np.frombuffer(line[::2],dtype=np.uint8)-48)
A=np.stack(rows)
assert A.shape==(2217,10609)
assert hashlib.sha256(A.tobytes()).hexdigest()=='be35148b13f2f01a041657717cab772bcb4a94b872b0d4d04a0cbed5eabd5d5b'
seen=set()
with open(witness_path,newline='') as f:
    for q in csv.DictReader(f):
        r,i,j,k,a,b,c=[int(q[s]) for s in ('row_zero_based','col_i','col_j','col_k','value_i','value_j','value_k')]
        assert 0<=r<2217 and r not in seen
        assert len({i,j,k})==3 and all(0<=x<10609 for x in (i,j,k))
        assert all(0<=x<6 for x in (a,b,c))
        assert list(np.flatnonzero((A[:,i]==a)&(A[:,j]==b)&(A[:,k]==c)))==[r]
        seen.add(r)
assert len(seen)==2217
print('PASS: every row has an exclusive triple assignment; no proper row subset covers.')
