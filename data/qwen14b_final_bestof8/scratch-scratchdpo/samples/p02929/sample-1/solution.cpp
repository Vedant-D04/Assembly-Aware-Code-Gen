#include <cstdio>
using namespace std;
typedef long long ll;
ll n,m,f[100001],s,t;
int main(){
scanf("%lld",&n);
char a[2*n];
scanf("%s",a+1);
for(int i=1;i<=n;++i){
f[i]=0;
if(a[i]=='B'){
if(a[i+n]=='B')f[i]=1;
else ++m,s=i,t=i+n;
}
else{
if(a[i+n]=='W')f[i]=1;
else ++m,s=i,t=i+n;
}
}
if(m&1)return printf("0"),0;
m>>=1;
if(!m)return printf("1"),0;
ll ans=1;
for(int i=1;i<=n;++i)ans=(ans*f[i])%1000000007;
for(int i=m-1;i>=1;--i)ans=ans*i%1000000007;
printf("%lld",ans);
}
