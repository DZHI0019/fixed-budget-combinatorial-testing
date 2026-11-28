// Verify the four-row obstruction census of the 357 retained correction rows.
#include<bits/stdc++.h>
#include<omp.h>
using namespace std;constexpr int N=2217,P=103,K=P*P,R=357,Q=P*(P-1),W=(R+63)/64;
using Case=array<int,4>;int mod(int x){x%=P;return x<0?x+P:x;}
uint64_t key(Case r){uint64_t k=0;for(int x:r){assert(1860<=x&&x<2217);k=k*512+(x-1860);}return k;}
Case parse(string l){Case r;assert(sscanf(l.c_str(),"%d,%d,%d,%d",&r[0],&r[1],&r[2],&r[3])==4);assert(r[0]<r[1]&&r[1]<r[2]&&r[2]<r[3]);return r;}
int main(){
 vector<uint8_t>A(size_t(K)*N);ifstream f("array.csv");string l;
 for(int r=0;r<N;r++){assert(getline(f,l));assert(l.size()==2*K-1);for(int c=0;c<K;c++){assert(l[2*c]>='0'&&l[2*c]<='5');if(c)assert(l[2*c-1]==',');A[size_t(c)*N+r]=l[2*c]-'0';}}assert(!getline(f,l));
 auto at=[&](int r,int c){return A[size_t(c)*N+r];};auto xval=[&](int c){return (2*(c/P)+c%P)%P;};
 // Actual matrix translation covariance, needed to align certificates at any equal correction coordinate.
 for(int r=0;r<N;r++)for(int c=0;c<K;c++){int rr=r,cc=mod(c/P+1)*P+mod(c%P-2);if(r>=6&&r<1860){int z=r-6,g=z/618,s=z%618;rr=6+g*618+(s/P)*P+mod(s%P+(g==0?1:g==1?-2:-1));}assert(at(r,c)==at(rr,cc));}
 // Confirm every correction cell has a private witness directly from the strengthened table.
 vector<uint32_t>ids(size_t(N)*K);ifstream idf("const_merge_witness_ids.bin",ios::binary);idf.read((char*)ids.data(),ids.size()*4);assert(idf.gcount()==(long long)ids.size()*4);
 ifstream tf("const_merge_triples.bin",ios::binary|ios::ate);auto sz=tf.tellg();assert(sz>0&&sz%12==0);tf.seekg(0);vector<array<int32_t,3>>triples(sz/12);tf.read((char*)triples.data(),sz);assert(tf.gcount()==sz);
 constexpr int NW=(N+63)/64;vector<uint64_t>mask(size_t(K)*6*NW);auto m=[&](int c,int v){return &mask[(size_t(c)*6+v)*NW];};
 for(int c=0;c<K;c++)for(int r=0;r<N;r++)m(c,at(r,c))[r/64]|=1ull<<(r%64);
 #pragma omp parallel for schedule(dynamic,8)
 for(int r=1860;r<N;r++)for(int c=0;c<K;c++){
   auto id=ids[size_t(r)*K+c];assert(id&&id<=triples.size());auto t=triples[id-1];assert(t[0]!=t[1]&&t[0]!=t[2]&&t[1]!=t[2]&&find(t.begin(),t.end(),c)!=t.end());for(int v:t)assert(0<=v&&v<K);
   auto x=m(t[0],at(r,t[0])),y=m(t[1],at(r,t[1])),z=m(t[2],at(r,t[2]));for(int w=0;w<NW;w++)assert((x[w]&y[w]&z[w])==(w==r/64?1ull<<(r%64):0ull));
 }
 // Independent common-column census: prefix triple, candidate fourth bits, check every unresolved key.
 unordered_set<uint64_t>res;ifstream rfile("correction_four_unresolved.csv");while(getline(rfile,l))assert(res.insert(key(parse(l))).second);assert(res.size()==3842625);
 vector<array<uint64_t,W>>cm(P*6);
 for(int x=0;x<P;x++)for(int r=0;r<R;r++)cm[x*6+at(1860+r,x)][r/64]|=1ull<<(r%64);
 long long total=0,left=0;
 #pragma omp parallel for schedule(dynamic,2) reduction(+:total,left)
 for(int a=0;a<R;a++)for(int b=a+1;b<R;b++)for(int c=b+1;c<R;c++){
  array<uint64_t,W>seen{};for(int x=0;x<P;x++){int u=at(a+1860,x),v=at(b+1860,x),z=at(c+1860,x);if(u==v||u==z||v==z)continue;for(int w=0;w<W;w++)seen[w]|=~(cm[x*6+u][w]|cm[x*6+v][w]|cm[x*6+z][w]);}
  total+=R-c-1;
  for(int w=(c+1)/64;w<W;w++){uint64_t bad=~seen[w];if(w==(c+1)/64&&((c+1)%64))bad&=~((1ull<<((c+1)%64))-1);if(w==W-1)bad&=(1ull<<(R%64))-1;while(bad){int d=w*64+__builtin_ctzll(bad);bad&=bad-1;assert(res.count(key({a+1860,b+1860,c+1860,d+1860})));left++;}}
 }
 assert(total==665485485&&left==(long long)res.size());cerr<<"PASS common column census "<<total-left<<" / "<<total<<", exact residual "<<left<<'\n';
 // Independently precompute exclusivity of every correction row on actual exceptional representatives.
 vector<array<int,3>>cs;vector<vector<bool>>unique(Q,vector<bool>(R));
 for(int x=0;x<P;x++)for(int d=1;d<P;d++){int j=cs.size();array<int,3>t={x,(x+d)%P,d*P+x};cs.push_back(t);int c[216]{},code[N];for(int r=0;r<N;r++)c[code[r]=36*at(r,t[0])+6*at(r,t[1])+at(r,t[2])]++;
  for(int r=1860;r<N;r++)unique[j][r-1860]=c[code[r]]==1;
 }
 auto priv=[&](int r,int j){assert(0<=j&&j<Q);return unique[j][r-1860];};
 auto scan=[&](const char*in,const char*next,const char*cert,int stage){
  ifstream a(in),b(next),f(cert,ios::binary);string l,n;bool has=bool(getline(b,n));long long ok=0,skip=0;
  while(getline(a,l)){Case r=parse(l);if(has&&n==l){skip++;has=bool(getline(b,n));continue;}
   if(stage==1){uint16_t j;assert(f.read((char*)&j,2));for(int rr:r)assert(priv(rr,j));}
   else if(stage==2){uint32_t v;assert(f.read((char*)&v,4));int h=v%3,e=v/3%4,j=v/12;assert(j<Q);int c=cs[j][h];for(int i=0;i<4;i++)if(i!=e){assert(priv(r[i],j));assert(at(r[i],c)!=at(r[e],c));}}
   else{uint16_t dat[4];assert(f.read((char*)dat,8));int i=dat[0],x=dat[1],j=dat[2],k=dat[3];assert(i<3&&x<P&&j<Q&&k<Q);int comb[3][4]={{0,1,2,3},{0,2,1,3},{0,3,1,2}};int p=r[comb[i][0]],q=r[comb[i][1]],u=r[comb[i][2]],v=r[comb[i][3]];
    assert(priv(p,j)&&priv(q,j)&&priv(u,k)&&priv(v,k));assert(any_of(cs[j].begin(),cs[j].end(),[&](int c){return xval(c)==x;}));assert(any_of(cs[k].begin(),cs[k].end(),[&](int c){return xval(c)==x;}));
    assert(at(p,x)!=at(u,x)&&at(p,x)!=at(v,x)&&at(q,x)!=at(u,x)&&at(q,x)!=at(v,x));
   }ok++;
  }
  assert(!has&&f.peek()==EOF);cerr<<"verified stage "<<stage<<" certified "<<ok<<" remaining "<<skip<<'\n';return pair<long long,long long>{ok,skip};
 };
 assert(scan("correction_four_unresolved.csv","correction_four_ap_unresolved.csv","correction_four_ap_certificates.bin",1)==make_pair(2798355LL,1044270LL));
 assert(scan("correction_four_ap_unresolved.csv","correction_four_ap3_unresolved.csv","correction_four_ap3_certificates.bin",2)==make_pair(417690LL,626580LL));
 assert(scan("correction_four_ap3_unresolved.csv","correction_four_pair2_unresolved.csv","correction_four_pair2_certificates.bin",3)==make_pair(626580LL,0LL));
 cout<<"PASS all 665485485 correction-only four-row deletions require >=4 new rows, with all other original rows fixed."<<endl;
}
