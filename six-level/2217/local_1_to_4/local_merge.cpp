#include <bits/stdc++.h>
using namespace std;
constexpr int P=103,N=2217,K=P*P;
int mod(int x){x%=P;return x<0?x+P:x;}
int inv(int x){for(int i=1;i<P;i++)if(mod(i*x)==1)return i;abort();}
using V=array<int,2>;
int dot(V a,V b){return mod(a[0]*b[0]+a[1]*b[1]);}
V mul(int s,V a){return {mod(s*a[0]),mod(s*a[1])};}
V add(V a,V b){return {mod(a[0]+b[0]),mod(a[1]+b[1])};}
int col(V a){return a[0]*P+a[1];}
int sc(int c,int t){return mod(c/P+t)*P+mod(c%P-2*t);}
int sr(int r,int t){if(r<6||r>=1860)return r;int q=r-6,g=q/618,s=q%618;return 6+g*618+(s/P)*P+mod(s%P+(g==0?t:g==1?-2*t:-t));}
int main(){
 vector<uint8_t>a((size_t)N*K);ifstream f("array.csv");string line;
 for(int r=0;r<N;r++){assert(getline(f,line));assert(line.size()==2*K-1);for(int c=0;c<K;c++){assert(line[2*c]>='0'&&line[2*c]<='5');if(c)assert(line[2*c-1]==',');a[(size_t)r*K+c]=line[2*c]-'0';}}assert(!getline(f,line));
 auto at=[&](int r,int c){return a[(size_t)r*K+c];};
 for(int r=0;r<N;r++)for(int c=0;c<K;c++)assert(at(r,c)==at(sr(r,1),sc(c,1)));
 cerr<<"PASS exact translation covariance over all cells\n";
 vector<uint8_t>tr((size_t)K*N);for(int r=0;r<N;r++)for(int c=0;c<K;c++)tr[(size_t)c*N+r]=at(r,c);
 vector<uint32_t>forced((size_t)N*K,0);vector<int>coverage(N);vector<array<int,3>>triples;vector<int>counts(216),code(N);int reps=0;
 auto mark=[&](int r,int c,uint32_t id){auto &q=forced[(size_t)r*K+c];if(!q){q=id;coverage[r]++;}};
 auto hunt=[&](array<int,3> cs){
  reps++;fill(counts.begin(),counts.end(),0);auto x=&tr[(size_t)cs[0]*N],y=&tr[(size_t)cs[1]*N],z=&tr[(size_t)cs[2]*N];for(int r=0;r<N;r++)counts[code[r]=36*x[r]+6*y[r]+z[r]]++;
  vector<int>unique;for(int r=0;r<N;r++)if(counts[code[r]]==1)unique.push_back(r);if(unique.empty())return;
  uint32_t base=triples.size()+1;for(int t=0;t<P;t++){array<int,3>d={sc(cs[0],t),sc(cs[1],t),sc(cs[2],t)};triples.push_back(d);for(int r:unique){int rr=sr(r,t);for(int c:d)mark(rr,c,base+t);}}
 };
 vector<V>F={{1,0},{0,1},{1,1},{2,1}};for(int g=0;g<4;g++){vector<V>h;for(int k=0;k<4;k++)if(k!=g)h.push_back(F[k]);V u={h[0][1],-h[0][0]},v={h[1][1],-h[1][0]};v=mul(dot(h[2],u)*inv(dot(h[2],v)),v);int scale=inv(dot(F[g],u));u=mul(scale,u);v=mul(scale,v);
  for(int d=1;d<P;d++)for(int x=0;x<P;x++){V b={0,x};hunt({col(b),col(add(b,mul(d,u))),col(add(b,mul(d,v)))});}cerr<<"block "<<g<<" reps "<<reps<<" min forced "<<*min_element(coverage.begin(),coverage.end())<<" full "<<count(coverage.begin(),coverage.end(),K)<<"\n";
 }
 hunt({2012,6323,3779});
 cerr<<"finished "<<reps<<" representatives, min "<<*min_element(coverage.begin(),coverage.end())<<" max "<<*max_element(coverage.begin(),coverage.end())<<" full "<<count(coverage.begin(),coverage.end(),K)<<"\n";
 // Keep compact proof: forced row-column witness table; pair scan reconstructs conflicts.
 ofstream cf("merge_forced_counts.csv");for(int r=0;r<N;r++)cf<<r<<','<<coverage[r]<<'\n';
 ofstream of("merge_witness_ids.bin",ios::binary);of.write((char*)forced.data(),forced.size()*sizeof(uint32_t));ofstream ot("merge_triples.bin",ios::binary);ot.write((char*)triples.data(),triples.size()*sizeof(array<int,3>));
 long long ok=0,unknown=0;ofstream unresolved("merge_unresolved.csv");for(int r=0;r<N;r++)for(int s=r+1;s<N;s++){int c=0;for(;c<K;c++)if(at(r,c)!=at(s,c)&&forced[(size_t)r*K+c]&&forced[(size_t)s*K+c])break;if(c==K){unknown++;unresolved<<r<<','<<s<<'\n';continue;}ok++;}
 cerr<<"CERTIFIED "<<ok<<" UNKNOWN "<<unknown<<" total "<<N*(N-1LL)/2<<"\n";
}
