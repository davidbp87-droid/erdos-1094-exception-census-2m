#include <bits/stdc++.h>
using namespace std;
// Lucas digit test via chunk tables
struct Lucas{
 int p,chunk; vector<char> ok; // ok[nchunk*chunk+kchunk]
 Lucas(int p_,int chunk_):p(p_),chunk(chunk_){
  ok.assign(chunk*chunk,1);
  for(int nn=0;nn<chunk;nn++)for(int kk=0;kk<chunk;kk++){int a=nn,b=kk;bool good=1;while(a||b){if(b%p>a%p){good=0;break;}a/=p;b/=p;}ok[nn*chunk+kk]=good;}
 }
 inline bool test(int n,int k) const { // p does NOT divide C(n,k)
   while(n||k){ if(!ok[(n%chunk)*chunk+(k%chunk)])return false; n/=chunk;k/=chunk; } return true;
 }
};
int main(int argc,char**argv){
 int lo=atoi(argv[1]),hi=atoi(argv[2]);
 vector<int> primes; vector<bool> comp(hi+1);
 for(int i=2;i<=hi;i++){if(!comp[i])primes.push_back(i); if((long long)i*i<=hi)for(int j=i*i;j<=hi;j+=i)comp[j]=1;}
 Lucas L3(3,729),L5(5,625),L7(7,343),L11(11,121),L13(13,169);
 long long pairs=0,s3=0,s5=0;
 for(int n=max(lo,4);n<=hi;n++){
  for(int k=(n-1)&n;k;k=(k-1)&n){
   if(k<2||2*k>n)continue; pairs++;
   int M=max(k,n/k);
   if(M>=3&&!L3.test(n,k))continue; s3++;
   if(M>=5&&!L5.test(n,k))continue; s5++;
   if(M>=7&&!L7.test(n,k))continue;
   if(M>=11&&!L11.test(n,k))continue;
   if(M>=13&&!L13.test(n,k))continue;
   bool exc=true;
   for(int p:primes){ if(p>M)break; if(p<=13)continue;
     int nn=n,kk=k; bool div=false;
     while(nn||kk){ if(kk%p>nn%p){div=true;break;} nn/=p;kk/=p; }
     if(div){exc=false;break;}
   }
   if(exc) cout<<"EXC "<<n<<" "<<k<<"\n";
  }
 }
 cerr<<"range "<<lo<<" "<<hi<<" pairs="<<pairs<<" surv3="<<s3<<" surv5="<<s5<<"\n";
}
