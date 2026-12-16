#include <cstdio>
#define INF 10000000000LL
int n;
long long l,a[200005],b[200005];
int main(){
	scanf("%lld%d",&l,&n);
	for(int i=0;i<n;i++)scanf("%lld",a+i);
	b[n]=INF;
	for(int i=n-1;i>=0;i--)b[i]=a[i+1]-a[i];
	b[0]=a[0];
	b[n+1]=l-a[n]+a[0];
	long long ans=0;
	for(int i=0;i<=n+1;i++){
		int j=(i+1)%n+1;
		if(b[i]>b[j])ans+=b[i];
	}
	printf("%lld\n",ans);
	return 0;
}
