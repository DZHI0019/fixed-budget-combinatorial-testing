#include <bits/stdc++.h>
using namespace std;
constexpr int N=2217,K=10609,W=(N+63)/64;
int main(){
 vector<uint8_t>a(size_t(N)*K);ifstream f("array.csv");string l;
 for(int r=0;r<N;r++){assert(getline(f,l));assert(l.size()==2*K-1);for(int c=0;c<K;c++){assert(l[2*c]>='0'&&l[2*c]<='5');if(c)assert(l[2*c-1]==',');a[size_t(r)*K+c]=l[2*c]-'0';}}assert(!getline(f,l));
 auto at=[&](int r,int c){return a[size_t(r)*K+c];};
 vector<uint64_t>mask(size_t(K)*6*W);auto m=[&](int c,int v){return &mask[(size_t(c)*6+v)*W];};
 for(int r=0;r<N;r++)for(int c=0;c<K;c++)m(c,at(r,c))[r/64]|=1ull<<(r%64);
 vector<uint32_t>ids(size_t(N)*K);ifstream idf("merge_witness_ids.bin",ios::binary);idf.read((char*)ids.data(),ids.size()*4);assert(idf.gcount()==(long long)ids.size()*4);assert(idf.peek()==EOF);
 ifstream tf("merge_triples.bin",ios::binary|ios::ate);auto sz=tf.tellg();assert(sz>0&&sz%12==0);tf.seekg(0);vector<array<int32_t,3>> triples(sz/12);tf.read((char*)triples.data(),sz);assert(tf.gcount()==sz);
 vector<uint8_t>validated(ids.size());long long nvalid=0;
 auto check=[&](int r,int c){size_t pos=size_t(r)*K+c;if(validated[pos])return;auto id=ids[pos];assert(id&&id<=triples.size());auto t=triples[id-1];for(int x:t)assert(0<=x&&x<K);assert(t[0]!=t[1]&&t[0]!=t[2]&&t[1]!=t[2]);assert(find(t.begin(),t.end(),c)!=t.end());
 auto b0=m(t[0],at(r,t[0])),b1=m(t[1],at(r,t[1])),b2=m(t[2],at(r,t[2]));for(int w=0;w<W;w++)assert((b0[w]&b1[w]&b2[w])==(w==r/64?1ull<<(r%64):0ull));validated[pos]=1;nvalid++;};
 long long pairs=0;for(int r=0;r<N;r++)for(int s=r+1;s<N;s++){bool proved=false;for(int c=0;c<K;c++)if(at(r,c)!=at(s,c)&&ids[size_t(r)*K+c]&&ids[size_t(s)*K+c]){check(r,c);check(s,c);proved=true;break;}assert(proved);pairs++;}
 assert(pairs==N*(N-1LL)/2);cout<<"PASS exact "<<pairs<<" pair obstructions; "<<nvalid<<" independently validated exclusive row-column witnesses.\n";
}
