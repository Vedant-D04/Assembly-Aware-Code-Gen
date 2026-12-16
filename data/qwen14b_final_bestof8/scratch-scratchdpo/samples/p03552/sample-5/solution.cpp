#include <stdio.h>
#define INF 1000000001

int main(){
	int n,z,w;
	scanf("%d %d %d",&n,&z,&w);
	int a[n];
	for(int i=0;i<n;i++){
		scanf("%d",&a[i]);
	}
	long long dp[n+1][2];
	dp[0][0]=INF;
	dp[0][1]=-INF;
	for(int i=1;i<=n;i++){
		dp[i][0]=dp[i-1][1];
		dp[i][1]=dp[i-1][0];
		if(i>1){
			if(dp[i-2][1]+a[i-1]-a[i-2]>dp[i][0]){
				dp[i][0]=dp[i-2][1]+a[i-1]-a[i-2];
			}
			if(dp[i-2][0]+a[i-2]-a[i-1]<dp[i][1]){
				dp[i][1]=dp[i-2][0]+a[i-2]-a[i-1];
			}
		}
		else{
			if(a[i-1]-z>dp[i][0]){
				dp[i][0]=a[i-1]-z;
			}
			if(z-a[i-1]<dp[i][1]){
				dp[i][1]=z-a[i-1];
			}
		}
	}
	printf("%lld",dp[n][1]);
	return 0;
}
