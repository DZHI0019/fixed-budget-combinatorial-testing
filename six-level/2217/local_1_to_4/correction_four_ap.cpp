#include<bits/stdc++.h>
using namespace std;constexpr int N=2217,P=103,K=P*P,R=357,Q=P*(P-1),W=(Q+63)/64;
int main(){vector<uint8_t>a(size_t(N)*K);ifstream f("array.csv");string l;for(int r=0;r<N;r++){assert(getline(f,l));for(int c=0;c<K;c++)a[size_t(c)*N+r]=l[2*c]-'0';}
 vector<array<uint64_t,W>>priv(R);vector<array<int,3>>cs;
 for(int x=0;x<P;x++)for(int d=1;d<P;d++){int i=x,j=(x+d)%P,k=d*P+x,id=cs.size();cs.push_back({i,j,k});int count[216]{},code[N];for(int r=0;r<N;r++)count[code[r]=36*a[i*N+r]+6*a[j*N+r]+a[k*N+r]]++;
  for(int r=1860;r<N;r++)if(count[code[r]]==1)priv[r-1860][id/64]|=1ull<<(id%64);
 }
 ifstream in("correction_four_unresolved.csv");ofstream out("correction_four_ap_unresolved.csv");long long good=0,bad=0;ofstream cert("correction_four_ap_certificates.bin",ios::binary);
 while(getline(in,l)){int x[4];assert(sscanf(l.c_str(),"%d,%d,%d,%d",&x[0],&x[1],&x[2],&x[3])==4);for(int i=0;i<4;i++)x[i]-=1860;
  int w=0;uint64_t bit=0;for(;w<W;w++)if((bit=priv[x[0]][w]&priv[x[1]][w]&priv[x[2]][w]&priv[x[3]][w]))break;
  if(w==W){bad++;out<<l<<'\n';continue;}good++;uint16_t q=w*64+__builtin_ctzll(bit);cert.write((char*)&q,2);
 }
 cout<<"Same-AP obstruction "<<good<<" remaining "<<bad<<endl;assert(good+bad==3842625);
}
