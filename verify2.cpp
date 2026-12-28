// Second implementation: Legendre valuations, no Lucas tables.
// Enumerates submask k (p=2 condition) for n<=50000 and tests
// v_p(C(n,k))==0 for every prime p<=max(k,n/k) via floor sums.
#include <bits/stdc++.h>
using namespace std;
long long vp_fact(long long m,long long p){long long s=0;while(m){m/=p;s+=m;}return s;}
int main(){
 int N=50000; vector<int> primes; vector<bool> comp(N+1);
 for(int i=2;i<=N;i++){if(!comp[i])primes.push_back(i); if((long long)i*i<=N)for(int j=i*i;j<=N;j+=i)comp[j]=1;}
 long long pairs=0; int found=0;
 for(int n=4;n<=N;n++) for(int k=(n-1)&n;k;k=(k-1)&n){
  if(k<2||2*k>n)continue; pairs++;
  int M=max(k,n/k); bool exc=true;
  for(int p:primes){ if(p>M)break;
   if(vp_fact(n,p)-vp_fact(k,p)-vp_fact(n-k,p)>0){exc=false;break;} }
  if(exc){cout<<"EXC "<<n<<" "<<k<<"\n";found++;}
 }
 cerr<<"verify2 pairs="<<pairs<<" found="<<found<<"\n";
 return found==14?0:1;
}
