#include<cstdio>
using namespace std;
int n,k,t,a[100],s[1<<10];
long long ans=1;
int main(){
	scanf("%d%d",&n,&k);
	for(int i=0;i<n;i++)scanf("%d",a+i),s[i+1]=s[i]^a[i];
	for(int i=0;i<(1<<n);i++)if(s[i]==k)ans=ans*(i?__builtin_popcount(i):1)%1000000007;
	printf("%lld\n",ans);
}
