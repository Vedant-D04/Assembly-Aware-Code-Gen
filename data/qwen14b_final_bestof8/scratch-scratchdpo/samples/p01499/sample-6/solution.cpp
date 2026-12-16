#include<cstdio>
#define MAXN 100000
#define MOD 1000000007
int dp[MAXN+1],a[MAXN+1];
int main(){
	int n,t,i,j;
	scanf("%d%d",&n,&t);
	for(i=1;i<=n;i++)scanf("%d",&a[i]);
	dp[1]=1;
	for(i=2;i<=n;i++){
		for(j=i-1;j>=1&&a[j]>=a[i];j--){
			if(a[j]-a[i]<=t)dp[i]=(dp[i]+dp[j])%MOD;
		}
	}
	long long ans=0;
	for(i=1;i<=n;i++)ans=(ans+dp[i])%MOD;
	printf("%lld",ans);
	return 0;
}
