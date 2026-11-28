#include<bits/stdc++.h>
using namespace std;constexpr int P=103,N=2217,K=P*P,W=(N+63)/64;
int mod(int x){x%=P;return x<0?x+P:x;}
int inv(int x){for(int i=1;i<P;i++)if(mod(i*x)==1)return i;abort();}
int sc(int c,int t){return mod(c/P+t)*P+mod(c%P-2*t);}
int main(){
 vector<uint8_t>A(size_t(N)*K);ifstream f("array.csv");string l;for(int r=0;r<N;r++){assert(getline(f,l));assert(l.size()==2*K-1);for(int c=0;c<K;c++)A[size_t(r)*K+c]=l[2*c]-'0';}
 vector<uint64_t>mask(size_t(K)*6*W);auto m=[&](int c,int v){return &mask[(size_t(c)*6+v)*W];};
 for(int r=0;r<N;r++)for(int c=0;c<K;c++)m(c,A[size_t(r)*K+c])[r/64]|=1ull<<(r%64);
 vector<int>lg(P);for(int j=0,x=1;j<P-1;j++,x=mod(x*5))lg[x]=j%6;
 vector<int>good;for(int r=2;r<P;r++){bool bad=false;for(int s=0;s<P;s++)if(s!=0&&s!=1&&s!=r&&lg[mod(-s)]==lg[mod(1-s)]&&lg[mod(-s)]==lg[mod(r-s)])bad=true;if(!bad)good.push_back(r);}
 // All two-distinct projected values admit monochromatic nonzero seed rows.
 for(int d=1;d<P;d++){bool ok=false;for(int s=1;s<P;s++)if(s!=d&&lg[mod(-s)]==lg[mod(d-s)])ok=true;assert(ok);}
 vector<uint32_t>ids(size_t(N)*K);ifstream idf("merge_witness_ids.bin",ios::binary);idf.read((char*)ids.data(),ids.size()*4);assert(idf.gcount()==(long long)ids.size()*4);
 ifstream tf("merge_triples.bin",ios::binary|ios::ate);auto sz=tf.tellg();tf.seekg(0);vector<array<int32_t,3>> triples(sz/12);tf.read((char*)triples.data(),sz);
 long long reps=0,found=0,added=0;
 int covered[6]{};for(int r=0;r<6;r++)for(int c=0;c<K;c++)covered[r]+=!!ids[size_t(r)*K+c];
 for(int r1:good)for(int r2:good)for(int r3:good)for(int a=1;a<P;a++)for(int b=1;b<P;b++){
  if(mod(a+b)==0||mod(r1*a+r2*b)!=mod(r3*(a+b)))continue;
  for(int x=0;x<P;x++){int i=x,j=a*P+mod(x+b),k=mod(r1*a)*P+mod(x+r2*b);reps++;
   for(int r=0;r<6;r++){
    auto v0=m(i,r),v1=m(j,r),v2=m(k,r);bool uniq=true;for(int w=0;w<W;w++)if((v0[w]&v1[w]&v2[w])!=(w==0?1ull<<r:0ull)){uniq=false;break;}if(!uniq)continue;
    found++;bool newx=false;for(int t=0;t<P;t++)for(int c:{sc(i,t),sc(j,t),sc(k,t)})if(!ids[size_t(r)*K+c])newx=true;
    if(!newx)continue;
    for(int t=0;t<P;t++){array<int32_t,3>p={sc(i,t),sc(j,t),sc(k,t)};triples.push_back(p);uint32_t id=triples.size();for(int c:p)if(!ids[size_t(r)*K+c]){ids[size_t(r)*K+c]=id;covered[r]++;added++;}}
   }
  }
 }
 cerr<<"reps "<<reps<<" unique "<<found<<" added "<<added<<" coverage";for(int c:covered)cerr<<' '<<c;cerr<<endl;
 ofstream out("const_merge_witness_ids.bin",ios::binary);out.write((char*)ids.data(),ids.size()*4);ofstream ot("const_merge_triples.bin",ios::binary);ot.write((char*)triples.data(),triples.size()*12);
}
