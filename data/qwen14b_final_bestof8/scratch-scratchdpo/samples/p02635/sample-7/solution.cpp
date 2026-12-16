#include<cstdio>
using namespace std;
int n,m,a[305],b[305];
#define N 998244353
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	if(n==1){printf("1");return 0;}
	if(m>=n-1){
		int s=0;
		for(int i=1;i<=n;i++)s+=a[i];
		printf("%lld",((long long)n*(n+1)/2)%N);return 0;
	}
	for(int i=1;i<=n;i++)b[i]=b[i-1]+(a[i]==1);
	for(int i=1;i<=n;i++)b[i]=(b[i]*i%N)*Ninv[i]%N;
	for(int i=1;i<=n;i++)b[i]=(b[i]-b[i-1]+N)%N;
	int ans=0;
	for(int i=1;i<=n;i++)ans=(ans+b[i])%N;
	ans=(ans*(m+1))%N;
	printf("%d",ans);
	return 0;
}
