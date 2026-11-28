#include<bits/stdc++.h>
#include<omp.h>
using namespace std;constexpr int N=2217,K=10609,P=103,R=363,Q=10506;
int real(int r){return r<6?r:r+1854;}
int main(){
 vector<uint8_t>A(size_t(N)*K);ifstream f("array.csv");string l;for(int r=0;r<N;r++){assert(getline(f,l));assert(l.size()==2*K-1);for(int c=0;c<K;c++){assert(l[2*c]>='0'&&l[2*c]<='5');A[size_t(c)*N+r]=l[2*c]-'0';}}
 auto at=[&](int r,int c){return A[size_t(c)*N+real(r)];};
 // For every actual exceptional representative, directly identify private fixed correction rows.
 vector<vector<int>>private_ap(Q);vector<array<int,3>>position(Q);
 for(int x=0;x<P;x++)for(int d=1;d<P;d++){int j=x*(P-1)+d-1,y=(x+d)%P,z=(x+2*d)%P;position[j]={x,y,z};int i=x,k=y,m=d*P+x;int c[216]{},code[N];for(int r=0;r<N;r++)c[code[r]=36*A[size_t(i)*N+r]+6*A[size_t(k)*N+r]+A[size_t(m)*N+r]]++;
  for(int r=6;r<R;r++)if(c[code[real(r)]]==1)private_ap[j].push_back(r);
 }
 vector<bitset<P>>edge(size_t(R)*R);
 // Alternative construction of the pair certificate relation: iterate actual private row pairs per AP.
 for(int j=0;j<Q;j++){auto &v=private_ap[j];for(size_t i=0;i<v.size();i++)for(size_t k=i+1;k<v.size();k++)for(int x:position[j])edge[size_t(v[i])*R+v[k]].set(x);}
 long long total=0,common=0,pair=0;
 #pragma omp parallel for schedule(dynamic,1) reduction(+:total,common,pair)
 for(int r=0;r<6;r++)for(int s=r+1;s<R;s++)for(int t=s+1;t<R;t++)for(int u=t+1;u<R;u++){
  total++;int row[4]={r,s,t,u};bool done=false;
  for(int x=P-1;x>=0;x--){int a=at(r,x),b=at(s,x),c=at(t,x),d=at(u,x);if(a!=b&&a!=c&&a!=d&&b!=c&&b!=d&&c!=d){common++;done=true;break;}}
  if(done)continue;
  for(int i=1;i<4&&!done;i++)for(int j=i+1;j<4&&!done;j++)if(row[i]>=6&&row[j]>=6){int other=6-i-j;assert(1<=other&&other<=3);auto &w=edge[size_t(row[i])*R+row[j]];
   for(int x=0;x<P;x++)if(w[x]){int a=at(row[i],x),b=at(row[j],x),c=at(row[other],x);if(a!=r&&b!=r&&c!=r&&a!=c&&b!=c){pair++;done=true;break;}}
  }
  assert(done);
 }
 assert(total==46078005&&common==45603975&&pair==474030);
 cout<<"PASS independently counted "<<total<<" fixed-only quadruples containing a constant: "<<common<<" common, "<<pair<<" paired private interaction certificate."<<endl;
}
