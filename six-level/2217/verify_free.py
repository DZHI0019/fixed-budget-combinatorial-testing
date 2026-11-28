"""Independent actual exported matrix verification, using the exact grid reduction.
No imports from a generator or search program.
"""
import gzip,hashlib,itertools,sys
import numpy as np
P=103;V=6
with gzip.open(sys.argv[1],'rb') as f:
 rows=[]
 for line in f:
  line=line.rstrip(b'\r\n')
  assert len(line)==2*P*P-1 and line[1::2]==b','*(P*P-1) and set(line[::2])<=set(b'012345')
  rows.append(np.frombuffer(line[::2],np.uint8)-48)
A=np.stack(rows)
N,K=A.shape
assert K==P*P and N>=1860
assert all(np.all(A[i]==i) for i in range(6))
print('matrix',N,K,'raw SHA256',hashlib.sha256(A.tobytes()).hexdigest(),flush=True)
x=np.arange(K)//P;y=np.arange(K)%P
maps=[x,y,(x+y)%P,(2*x+y)%P]
log=np.zeros(P,dtype=int)
for j in range(P-1):log[pow(5,j,P)]=j%6
# Independently verify each actual matrix cell. Each zero fibre may depend only on correction coordinate and symbol.
for g,q in enumerate(maps[:3]):
 for s in range(6):
  lookup=None
  for shift in range(P):
   row=A[6+g*618+s*P+shift]
   zero=q==shift
   assert np.all(row[~zero]==(log[(q[~zero]-shift)%P]+s)%6)
   part=np.empty(P,dtype=np.uint8);part[maps[3][zero]]=row[zero]
   assert len(set(maps[3][zero]))==P
   if lookup is None:lookup=part
   else:assert np.array_equal(lookup,part)
print('PASS: all modified seed cells obey the zero-fibre structure',flush=True)
for row in A[1860:]:
 assert np.array_equal(row,row[:P][maps[3]])
# Verify ALL triples of distinct projected indices against only rows with no zero fibre at these indices.
mask=[[0]*6 for _ in range(P)]
for s in range(6):
 for shift in range(P):
  bit=1<<(s*P+shift)
  for i in range(P):
   if i!=shift:mask[i][(log[(i-shift)%P]+s)%6]|=bit
for i,j,k in itertools.combinations(range(P),3):
 for a in range(6):
  for b in range(6):
   pair=mask[i][a]&mask[j][b]
   for c in range(6):
    if a==b==c:continue # constants already verified
    assert pair&mask[k][c],(i,j,k,a,b,c)
print('PASS: all 176851 distinct projected triples, every nonmonochromatic assignment, independently of zero-fibre values',flush=True)
# If no projection separates a grid triple, its shape is (a,b),(a,b+d),(a+d,b).
# For fixed correction x=2a+b and d, translating (a,b) while keeping x fixed only permutes each block's shifts.
# Therefore representative a=0,b=x for each x,d covers the full exceptional family.
for x in range(P):
 for d in range(1,P):
  cols=[x,(x+d)%P,d*P+x]
  B=A[:,cols].astype(np.int16);codes=B[:,0]*36+B[:,1]*6+B[:,2]
  assert np.all(np.bincount(codes,minlength=216)>0),(x,d)
print('PASS: all 10506 ordered exceptional representatives, all 216 tuples directly checked against actual matrix',flush=True)
print('PASS: full coverage via exhaustive finite reduction')
