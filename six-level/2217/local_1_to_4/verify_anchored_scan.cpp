// Exhaustive common-column obstruction census, reducing by verified translation symmetry.
#include<bits/stdc++.h>
#include<omp.h>
using namespace std;constexpr int N=2217,K=10609,P=103,W=(N+63)/64;
int mod(int x){x%=P;return x<0?x+P:x;}
int sc(int c,int t){return mod(c/P+t)*P+mod(c%P-2*t);}
int sr(int r,int t){if(r<6||r>=1860)return r;int q=r-6,g=q/618,s=q%618;return 6+g*618+(s/P)*P+mod(s%P+(g==0?t:g==1?-2*t:-t));}
int main(int argc,char**argv){int lo=argc>1?atoi(argv[1]):0,hi=argc>2?atoi(argv[2]):18;
 vector<uint8_t>a(size_t(N)*K);ifstream f("array.csv");string l;for(int r=0;r<N;r++){assert(getline(f,l));assert(l.size()==2*K-1);for(int c=0;c<K;c++)a[size_t(r)*K+c]=l[2*c]-'0';}
 auto at=[&](int r,int c){return a[size_t(r)*K+c];};
 vector<uint32_t>ids(size_t(N)*K);ifstream idf("const_merge_witness_ids.bin",ios::binary);idf.read((char*)ids.data(),ids.size()*4);assert(idf.gcount()==(long long)ids.size()*4);
 auto forced=[&](int r,int c){return ids[size_t(r)*K+c]!=0;};
 for(int r=0;r<N;r++)for(int c=0;c<K;c++){assert(at(r,c)==at(sr(r,1),sc(c,1)));assert(forced(r,c)==forced(sr(r,1),sc(c,1)));}
 int index[64];fill(index,index+64,-1);int n=0;for(int x=0;x<64;x++)if(__builtin_popcount(x)==3)index[x]=n++;assert(n==20);
 vector<uint64_t>symbols(size_t(K)*6*W);
 auto sym=[&](int c,int v){return &symbols[(size_t(c)*6+v)*W];};
 for(int c=0;c<K;c++)for(int r=0;r<N;r++)if(forced(r,c))sym(c,at(r,c))[r/64]|=1ull<<(r%64);
 vector<uint64_t>m(size_t(K)*20*W);auto om=[&](int c,int z){return &m[(size_t(c)*20+index[z])*W];};
 for(int c=0;c<K;c++)for(int z=0;z<64;z++)if(index[z]>=0)for(int v=0;v<6;v++)if(!(z>>v&1)){auto a=sym(c,v);auto b=om(c,z);for(int w=0;w<W;w++)b[w]|=a[w];}
 set<array<int,3>> expected;ifstream rfile("three_merge_const_unresolved.csv");while(getline(rfile,l)){array<int,3>q;assert(sscanf(l.c_str(),"%d,%d,%d",&q[0],&q[1],&q[2])==3);assert(expected.insert(q).second);}assert(expected.size()==1755);
 for(int t=lo;t<hi;t++){
  int anchor=t==18?-1:6+t*P;vector<int>rows;for(int r=0;r<N;r++)if((r<6||r>=1860||(anchor>=0&&r>anchor))&&r!=anchor)rows.push_back(r);
  if(anchor<0){cerr<<"fixed-only not handled by this loop"<<endl;continue;}
  int M=rows.size();vector<array<uint64_t,W>>suffix(M+1);for(int i=M-1;i>=0;i--){suffix[i]=suffix[i+1];int r=rows[i];suffix[i][r/64]|=1ull<<(r%64);}
  long long total=0,bad=0;
  #pragma omp parallel for schedule(dynamic,4) reduction(+:total,bad)
  for(int i=0;i<M;i++)for(int j=i+1;j<M;j++){
   int r=rows[i],s=rows[j];auto todo=suffix[j+1];int rem=M-j-1;total+=rem;
   // Scan correction coordinate fibers in a fixed permutation of columns (a dimension traverses rapidly).
   for(int seq=0;seq<K&&rem;seq++){
    int c=(seq*137)%K;if(!forced(anchor,c)||!forced(r,c)||!forced(s,c))continue;int z=(1<<at(anchor,c))|(1<<at(r,c))|(1<<at(s,c));if(index[z]<0)continue;auto k=om(c,z);rem=0;
    for(int w=0;w<W;w++){todo[w]&=~k[w];rem+=__builtin_popcountll(todo[w]);}
   }
   if(rem){bad+=rem;
    #pragma omp critical
    {for(int w=0;w<W;w++)while(todo[w]){int u=64*w+__builtin_ctzll(todo[w]);todo[w]&=todo[w]-1;assert(expected.count({r,s,u}));}}
   }
  }
  assert(total==M*(M-1LL)*(M-2LL)/6&&bad==1755);cerr<<"anchor "<<t<<" row "<<anchor<<" cases "<<total<<" common column "<<total-bad<<" residual "<<bad<<endl;
 }
}
