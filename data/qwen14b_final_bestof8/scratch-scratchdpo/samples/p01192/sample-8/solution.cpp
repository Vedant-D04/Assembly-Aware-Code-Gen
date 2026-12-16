#include<cstdio>
#define maxn 500000
int n, coin[55], dp[maxn+10], T=0;
int main(){
	while(scanf("%d", &n), n){
		int flag=1; ++T;
		for(int i=1; i<=n; scanf("%d", &coin[i]), ++i);
		for(int i=0; i<=maxn; dp[i]=maxn+10, ++i);
		dp[0]=0;
		for(int i=1; i<=n; ++i)
			for(int j=coin[i]; j<=maxn; ++j)
				dp[j]=dp[j-coin[i]]+1;
		for(int i=1; i<=maxn&&flag; ++i)
			if(dp[i]==maxn+10){ printf("Case #%d: Cannot pay some amount\n", T); flag=0; }
		if(!flag) continue;
		flag=1;
		for(int i=1; i<=maxn&&flag; ++i){
			int cnt=0, tmp=i;
			for(int j=n; j>=1; --j){
				cnt+=(tmp/coin[j]);
				tmp%=coin[j];
			}
			if(cnt!=dp[i]){ printf("Case #%d: Cannot use greedy algorithm\n", T); flag=0; }
		}
		if(flag) printf("Case #%d: OK\n", T);
	}
	return 0;
}
