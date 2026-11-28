// Independently validate all supplied exclusive witnesses, then exhaust triples.
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
constexpr int N=2217,K=10609,W=(N+63)/64;
int main(){
 vector<uint8_t>a(size_t(N)*K);ifstream f("array.csv");string l;
 for(int r=0;r<N;r++){assert(getline(f,l));assert(l.size()==2*K-1);for(int c=0;c<K;c++){assert(l[2*c]>='0'&&l[2*c]<='5');if(c)assert(l[2*c-1]==',');a[size_t(r)*K+c]=l[2*c]-'0';}}assert(!getline(f,l));
 auto at=[&](int r,int c){return a[size_t(r)*K+c];};
 vector<uint64_t>mask(size_t(K)*6*W);auto m=[&](int c,int v){return &mask[(size_t(c)*6+v)*W];};
 for(int r=0;r<N;r++)for(int c=0;c<K;c++)m(c,at(r,c))[r/64]|=1ull<<(r%64);
 vector<uint32_t>ids(size_t(N)*K);ifstream idf("const_merge_witness_ids.bin",ios::binary);idf.read((char*)ids.data(),ids.size()*4);assert(idf.gcount()==(long long)ids.size()*4);assert(idf.peek()==EOF);
 ifstream tf("const_merge_triples.bin",ios::binary|ios::ate);auto sz=tf.tellg();assert(sz>0&&sz%12==0);tf.seekg(0);vector<array<int32_t,3>> triples(sz/12);tf.read((char*)triples.data(),sz);assert(tf.gcount()==sz);
 long long nvalid=0;
 #pragma omp parallel for reduction(+:nvalid) schedule(dynamic,16)
 for(int r=0;r<N;r++)for(int c=0;c<K;c++){auto id=ids[size_t(r)*K+c];if(!id)continue;assert(id<=triples.size());auto t=triples[id-1];for(int x:t)assert(0<=x&&x<K);assert(t[0]!=t[1]&&t[0]!=t[2]&&t[1]!=t[2]);assert(find(t.begin(),t.end(),c)!=t.end());
 auto b0=m(t[0],at(r,t[0])),b1=m(t[1],at(r,t[1])),b2=m(t[2],at(r,t[2]));for(int w=0;w<W;w++)assert((b0[w]&b1[w]&b2[w])==(w==r/64?1ull<<(r%64):0ull));nvalid++;}
 cerr<<"validated exclusive row-column witnesses "<<nvalid<<endl;
 // for a column and two different symbols, build mask of all validated rows with other symbols.
 vector<uint64_t>other(size_t(K)*15*W);int ix[6][6]{};int j=0;for(int v=0;v<6;v++)for(int u=v+1;u<6;u++)ix[v][u]=ix[u][v]=j++;
 auto o=[&](int c,int v,int u){return &other[(size_t(c)*15+ix[v][u])*W];};
 for(int c=0;c<K;c++)for(int r=0;r<N;r++)if(ids[size_t(r)*K+c])for(int v=0;v<6;v++)if(v!=at(r,c))for(int u=v+1;u<6;u++)if(u!=at(r,c))o(c,v,u)[r/64]|=1ull<<(r%64);
 long long missing=0,total=0,fully=0;
 ofstream bad("three_merge_const_unresolved.csv");
 #pragma omp parallel for schedule(dynamic,4) reduction(+:missing,total,fully)
 for(int r=0;r<N;r++)for(int s=r+1;s<N;s++){
  uint64_t todo[W];for(int w=0;w<W;w++)todo[w]=~0ull;todo[W-1]&=(1ull<<(N%64))-1;
  for(int w=0;w<(s+1)/64;w++)todo[w]=0;
  if((s+1)%64)todo[(s+1)/64]&=~((1ull<<((s+1)%64))-1);
  int remain=N-s-1;total+=remain;
  for(int c=0;c<K&&remain;c++){int v=at(r,c),u=at(s,c);if(v==u||!ids[size_t(r)*K+c]||!ids[size_t(s)*K+c])continue;
    auto b=o(c,v,u);remain=0;for(int w=(s+1)/64;w<W;w++){todo[w]&=~b[w];remain+=__builtin_popcountll(todo[w]);}
  }
  if(!remain)fully++;else{missing+=remain;
   #pragma omp critical
   {for(int w=(s+1)/64;w<W;w++)while(todo[w]){int t=w*64+__builtin_ctzll(todo[w]);bad<<r<<','<<s<<','<<t<<'\n';todo[w]&=todo[w]-1;}}
  }
 }
 assert(total==N*(N-1LL)*(N-2LL)/6);
 cout<<"CERTIFIED "<<total-missing<<" UNKNOWN "<<missing<<" TOTAL "<<total<<" fully covered pair prefixes "<<fully<<"\n";
}
