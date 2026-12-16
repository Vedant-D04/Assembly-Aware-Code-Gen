#include<cstdio>
using namespace std;
int main(){
long long a,b;
scanf("%lld%lld",&a,&b);
long long t=a/__gcd(a,b);
int ans=0;
for(int i=2;i*i<=t;i++){
    if(t%i==0){
        ans++;
        while(t%i==0)t/=i;
    }
}
if(t>1)ans++;
printf("%d",ans+1);
return 0;
}
