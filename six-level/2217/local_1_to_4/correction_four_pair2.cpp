#include<bits/stdc++.h>
using namespace std;constexpr int N=2217,P=103,K=P*P,R=357,Q=P*(P-1),W=(Q+63)/64;
int main(){vector<uint8_t>a(size_t(N)*K);ifstream f("array.csv");string l;for(int r=0;r<N;r++){assert(getline(f,l));for(int c=0;c<K;c++)a[size_t(c)*N+r]=l[2*c]-'0';}
 vector<array<uint64_t,W>>priv(R);vector<array<int,3>>cs;
 for(int x=0;x<P;x++)for(int d=1;d<P;d++){int i=x,j=(x+d)%P,k=d*P+x,id=cs.size();cs.push_back({i,j,k});int count[216]{},code[N];for(int r=0;r<N;r++)count[code[r]=36*a[i*N+r]+6*a[j*N+r]+a[k*N+r]]++;
  for(int r=1860;r<N;r++)if(count[code[r]]==1)priv[r-1860][id/64]|=1ull<<(id%64);
 }
 // For each pair, retain a representative AP where both rows are unique, incident to each possible correction coordinate.
 vector<array<int16_t,P>>wit(size_t(R)*R);for(auto &x:wit)x.fill(-1);
 for(int r=0;r<R;r++)for(int s=r+1;s<R;s++){
  auto &t=wit[size_t(r)*R+s];for(int w=0;w<W;w++){uint64_t b=priv[r][w]&priv[s][w];while(b){int j=64*w+__builtin_ctzll(b);b&=b-1;for(int c:cs[j]){int x=(2*(c/P)+c%P)%P;if(t[x]<0)t[x]=j;}}}
 }
 ifstream in("correction_four_ap3_unresolved.csv");ofstream out("correction_four_pair2_unresolved.csv");long long good=0,bad=0;ofstream cert("correction_four_pair2_certificates.bin",ios::binary);
 int comb[3][4]={{0,1,2,3},{0,2,1,3},{0,3,1,2}};
 while(getline(in,l)){int row[4];assert(sscanf(l.c_str(),"%d,%d,%d,%d",&row[0],&row[1],&row[2],&row[3])==4);for(int &r:row)r-=1860;bool ok=false;
  for(int i=0;i<3&&!ok;i++){int r=row[comb[i][0]],s=row[comb[i][1]],t=row[comb[i][2]],u=row[comb[i][3]];auto &w=wit[size_t(r)*R+s],&z=wit[size_t(t)*R+u];
   for(int x=0;x<P;x++){if(w[x]<0||z[x]<0)continue;int A=a[x*N+r+1860],B=a[x*N+s+1860],C=a[x*N+t+1860],D=a[x*N+u+1860];if(A!=C&&A!=D&&B!=C&&B!=D){uint16_t dat[4]={(uint16_t)i,(uint16_t)x,(uint16_t)w[x],(uint16_t)z[x]};cert.write((char*)dat,sizeof(dat));ok=true;break;}}
  }
  if(ok)good++;else{bad++;out<<l<<'\n';}
 }
 cout<<"Two private AP pairs with disjoint symbols "<<good<<" remaining "<<bad<<endl;assert(good+bad==626580);
}
