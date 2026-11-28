#include<bits/stdc++.h>
#include<omp.h>
using namespace std;constexpr int N=2217,P=103,K=P*P,R=363,Q=P*(P-1),W=(Q+63)/64;
int real(int r){return r<6?r:r-6+1860;}
int main(){vector<uint8_t>a(size_t(N)*K);ifstream f("array.csv");string l;for(int r=0;r<N;r++){assert(getline(f,l));for(int c=0;c<K;c++)a[size_t(c)*N+r]=l[2*c]-'0';}
 auto at=[&](int r,int c){return a[size_t(c)*N+real(r)];};
 vector<array<uint64_t,W>>priv(R);vector<array<int,3>>cs;
 for(int x=0;x<P;x++)for(int d=1;d<P;d++){int i=x,j=(x+d)%P,k=d*P+x,id=cs.size();cs.push_back({i,j,k});int count[216]{},code[N];for(int r=0;r<N;r++)count[code[r]=36*a[i*N+r]+6*a[j*N+r]+a[k*N+r]]++;
  for(int r=6;r<R;r++)if(count[code[real(r)]]==1)priv[r][id/64]|=1ull<<(id%64);
 }
 vector<bitset<P>> pairx(size_t(R)*R);for(int r=6;r<R;r++)for(int s=r+1;s<R;s++)for(int w=0;w<W;w++){uint64_t b=priv[r][w]&priv[s][w];while(b){int j=64*w+__builtin_ctzll(b);b&=b-1;for(int c:cs[j])pairx[size_t(r)*R+s].set((2*(c/P)+c%P)%P);}}
 long long total=0,g1=0,g2=0,g3=0,bad=0;ofstream out("fixed_constant_four_unresolved.csv");
 #pragma omp parallel for schedule(dynamic,1) reduction(+:total,g1,g2,g3,bad)
 for(int a0=0;a0<6;a0++)for(int b=a0+1;b<R;b++)for(int c=b+1;c<R;c++)for(int d=c+1;d<R;d++){
  int row[4]={a0,b,c,d};total++;bool solved=false;
  for(int x=0;x<P;x++){int s=(1<<at(a0,x))|(1<<at(b,x))|(1<<at(c,x))|(1<<at(d,x));if(__builtin_popcount(s)==4){solved=true;g1++;break;}}
  if(solved)continue;
  // A pair of correction rows with private assignments on one AP, other two rows
  // private somewhere at shared coordinate x; at x both outsider symbols differ
  // from each other and from both pair symbols.
  for(int i=1;i<4&&!solved;i++)for(int j=i+1;j<4&&!solved;j++){int r=row[i],s=row[j];if(r<6||s<6)continue;int q=-1;for(int k=1;k<4;k++)if(k!=i&&k!=j)q=row[k];assert(q>=0);
    auto &w=pairx[size_t(r)*R+s];for(int x=0;x<P;x++)if(w[x]){
      int u=at(r,x),v=at(s,x),z=at(q,x);if(a0!=u&&a0!=v&&a0!=z&&z!=u&&z!=v){g2++;solved=true;break;}
    }
  }
  if(solved)continue;
  // Three correction private on a common AP; constant private at an incident coordinate
  // where its symbol differs from all three.
  if(b>=6)for(int w=0;w<W&&!solved;w++){uint64_t bits=priv[b][w]&priv[c][w]&priv[d][w];while(bits){int j=64*w+__builtin_ctzll(bits);bits&=bits-1;for(int x:cs[j])if(at(b,x)!=a0&&at(c,x)!=a0&&at(d,x)!=a0){g3++;solved=true;break;}if(solved)break;}}
  if(!solved){bad++;
   #pragma omp critical
   out<<real(a0)<<','<<real(b)<<','<<real(c)<<','<<real(d)<<'\n';
  }
 }
 assert(total==R*(R-1LL)*(R-2LL)*(R-3LL)/24-665485485);cout<<"fixed subsets with >=1 constant "<<total<<" common "<<g1<<" pair "<<g2<<" triple "<<g3<<" unresolved "<<bad<<endl;
}
