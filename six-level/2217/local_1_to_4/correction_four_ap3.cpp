#include<bits/stdc++.h>
using namespace std;constexpr int N=2217,P=103,K=P*P,R=357,Q=P*(P-1),W=(Q+63)/64;
int main(){vector<uint8_t>a(size_t(N)*K);ifstream f("array.csv");string l;for(int r=0;r<N;r++){assert(getline(f,l));for(int c=0;c<K;c++)a[size_t(c)*N+r]=l[2*c]-'0';}
 vector<array<uint64_t,W>>priv(R);vector<array<int,3>>cs;
 for(int x=0;x<P;x++)for(int d=1;d<P;d++){int i=x,j=(x+d)%P,k=d*P+x,id=cs.size();cs.push_back({i,j,k});int count[216]{},code[N];for(int r=0;r<N;r++)count[code[r]=36*a[i*N+r]+6*a[j*N+r]+a[k*N+r]]++;
  for(int r=1860;r<N;r++)if(count[code[r]]==1)priv[r-1860][id/64]|=1ull<<(id%64);
 }
 ifstream in("correction_four_ap_unresolved.csv");ofstream out("correction_four_ap3_unresolved.csv");long long good=0,bad=0;ofstream cert("correction_four_ap3_certificates.bin",ios::binary);
 while(getline(in,l)){int row[4];assert(sscanf(l.c_str(),"%d,%d,%d,%d",&row[0],&row[1],&row[2],&row[3])==4);bool ok=false;
  for(int e=0;e<4&&!ok;e++){int q[3],n=0;for(int i=0;i<4;i++)if(i!=e)q[n++]=row[i];
   for(int w=0;w<W&&!ok;w++){uint64_t b=priv[q[0]-1860][w]&priv[q[1]-1860][w]&priv[q[2]-1860][w];while(b){int j=64*w+__builtin_ctzll(b);b&=b-1;
    for(int h=0;h<3;h++){int c=cs[j][h],v=a[c*N+row[e]];if(v!=a[c*N+q[0]]&&v!=a[c*N+q[1]]&&v!=a[c*N+q[2]]){uint32_t code=(j*4+e)*3+h;cert.write((char*)&code,4);ok=true;break;}}if(ok)break;
   }}
  }
  if(ok)good++;else{bad++;out<<l<<'\n';}
 }
 cout<<"Three same-AP + fourth conflicting witness "<<good<<" remaining "<<bad<<endl;assert(good+bad==1044270);
}
