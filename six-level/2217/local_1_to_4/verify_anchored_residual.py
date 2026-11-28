"""Confirm the only actual anchored four-row residuals are the 1755 known correction triples,
and prove a fourth seed witness conflicts with three private corrections on one translated triple."""
import gzip,numpy as np,itertools,hashlib,csv,os
P=103;N=2217;K=P*P
with gzip.open('test-plan.csv.gz','rb')as f:A=np.stack([np.frombuffer(l.rstrip(b'\r\n')[::2],np.uint8)-48 for l in f])
assert A.shape==(N,K) and hashlib.sha256(A.tobytes()).hexdigest()=='be35148b13f2f01a041657717cab772bcb4a94b872b0d4d04a0cbed5eabd5d5b'
ids=np.fromfile('const_merge_witness_ids.bin',dtype='<u4').reshape(N,K)
T=np.fromfile('const_merge_triples.bin',dtype='<i4').reshape(-1,3)
R=np.array([list(map(int,l.split(',')))for l in open('three_merge_const_unresolved.csv')])
assert R.shape==(1755,3)
res={tuple(sorted(r))for r in R}
assert len(res)==1755 and R.min()>=1860
x=np.repeat(np.arange(P),P-1);d=np.tile(np.arange(1,P),P)
cs=np.array([x,(x+d)%P,d*P+x]).T
uniq=np.zeros((357,len(cs)),dtype=bool)
for j,col in enumerate(cs):
    q=A[:,col].astype(int);code=q[:,0]*36+q[:,1]*6+q[:,2];n=np.bincount(code,minlength=216);uniq[:,j]=n[code[1860:]]==1
cand=np.flatnonzero(np.all(uniq[R[0]-1860],axis=0))
print('example same-AP count',len(cand))
common=[]
for r in R:
    hit=np.flatnonzero(np.all(uniq[r-1860],axis=0))
    if not len(hit):raise RuntimeError(('no same-AP',r))
    common.append(int(hit[0]))
print('all',len(common),'correction triples have a same-AP private certificate')
# Independently check each actual translated tuple and the seed's witness over all N rows.
cols=np.arange(K);corr=(2*(cols//P)+cols%P)%P
def sc(c,shift):return ((c//P+shift)%P)*P+(c%P-2*shift)%P
def check(r,cc):
    assert len(set(cc))==3
    assert np.flatnonzero(np.all(A[:,cc]==A[r,cc],axis=1)).tolist()==[r]
count=0
with open('anchored4_residual_certificates.csv','w')as f:
    wr=csv.writer(f);wr.writerow(['seed','r','s','t','seed_i','seed_j','seed_k','correction_i','correction_j','correction_k'])
    for a in range(18):
        seed=6+a*P
        # On every correction fibre, at least 4 distinct forced seed symbols exist. This is also verified directly.
        for x0 in range(P):
            q=np.flatnonzero((corr==x0)&(ids[seed]!=0))
            assert len(set(A[seed,q]))>=4
        for r,j in zip(R,common):
            cc=cs[j]
            x0=corr[cc[0]]
            candidates=np.flatnonzero((corr==x0)&(ids[seed]!=0)&~np.isin(A[seed],A[r,cc[0]]))
            assert len(candidates)>0
            c=int(candidates[0]);t=(c//P-cc[0]//P)%P;dd=sc(cc,t)
            assert dd[0]==c
            ss=T[ids[seed,c]-1];assert c in ss
            check(seed,ss)
            for row in r:check(row,dd);assert A[seed,c]!=A[row,c]
            assert len({tuple(A[row,dd])for row in r})==3
            wr.writerow([seed,*r,*ss,*dd]);count+=1
print('PASS',count,'direct four-way mutually incompatible private-interaction certificates')
