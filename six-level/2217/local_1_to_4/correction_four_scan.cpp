#include<bits/stdc++.h>
#include<omp.h>
using namespace std;constexpr int R=357,P=103,W=(R+63)/64;
int main(){int A[R][P];ifstream f("array.csv");string s;for(int r=0;r<2217;r++){assert(getline(f,s));if(r>=1860)for(int x=0;x<P;x++)A[r-1860][x]=s[2*x]-'0';}
 vector<array<uint64_t,W>>m(P*64);for(int x=0;x<P;x++)for(int r=0;r<R;r++)for(int v=0;v<64;v++)if(!(v>>A[r][x]&1))m[x*64+v][r/64]|=1ull<<(r%64);
 long long missing=0,total=0;ofstream out("correction_four_unresolved.csv");int examples=0;
 #pragma omp parallel for schedule(dynamic,2) reduction(+:missing,total)
 for(int a=0;a<R;a++)for(int b=a+1;b<R;b++)for(int c=b+1;c<R;c++){
   uint64_t todo[W];fill(todo,todo+W,~0ull);todo[W-1]&=(1ull<<(R%64))-1;for(int w=0;w<(c+1)/64;w++)todo[w]=0;if((c+1)%64)todo[(c+1)/64]&=~((1ull<<((c+1)%64))-1);
   int remain=R-c-1;total+=remain;
   for(int x=0;x<P&&remain;x++){int s=(1<<A[a][x])|(1<<A[b][x])|(1<<A[c][x]);if(__builtin_popcount(s)!=3)continue;auto h=m[x*64+s];remain=0;for(int w=(c+1)/64;w<W;w++){todo[w]&=~h[w];remain+=__builtin_popcountll(todo[w]);}}
   if(remain){missing+=remain;
      #pragma omp critical
      {for(int w=(c+1)/64;w<W;w++)while(todo[w]){int d=w*64+__builtin_ctzll(todo[w]);todo[w]&=todo[w]-1;out<<a+1860<<','<<b+1860<<','<<c+1860<<','<<d+1860<<'\n';}}
   }
 }
 assert(total==R*(R-1LL)*(R-2LL)*(R-3LL)/24);
 cout<<"correction-only 4-for-3 common column obstruction: "<<total-missing<<" / "<<total<<" unresolved "<<missing<<'\n';
}
