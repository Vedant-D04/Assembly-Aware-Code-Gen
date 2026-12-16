#include <stdio.h>
int main(){
	int n;scanf("%d",&n);
	int v[n],c[n];
	for(int i=0;i<n;i++)scanf("%d",&v[i]);
	for(int i=0;i<n;i++)scanf("%d",&c[i]);
	int dp[1005]={0};
	for(int i=0;i<n;i++){
		for(int j=1000;j>=c[i];j--){
			dp[j]=dp[j]>dp[j-c[i]]+v[i]-c[i]?dp[j]:dp[j-c[i]]+v[i]-c[i];
		}
	}
	printf("%d\n",dp[1000]);
	return 0;
}
