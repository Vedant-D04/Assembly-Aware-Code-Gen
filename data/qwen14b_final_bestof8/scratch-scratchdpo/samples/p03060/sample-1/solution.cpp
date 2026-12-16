#include <stdio.h>
int N;
int V[21], C[21];
int dp[2050];
int main(){
scanf("%d",&N);
for(int i=1;i<=N;i++) scanf("%d",V+i);
for(int i=1;i<=N;i++) scanf("%d",C+i);
for(int i=1;i<=N;i++){
	for(int j=2000;j>=C[i];j--){
		dp[j]=dp[j]>dp[j-C[i]]+V[i]-C[i]?dp[j]:dp[j-C[i]]+V[i]-C[i];
	}
}
printf("%d\n",dp[2000]);
return 0;
}
