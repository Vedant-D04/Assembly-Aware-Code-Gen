#include<cstdio>
#include<algorithm>
#define MAXM 1000
#define MAXN 100
int mp[MAXM],dam[MAXM],n,m,hasall;
long long dp[MAXN][MAXM];
char tar[20];
int main(){
	while(scanf("%d",&n),n){
		hasall=0;
		for(int i=0;i<n;++i)scanf("%lld",&dp[i][0]);
		scanf("%d",&m);
		for(int i=0;i<m;++i){
			scanf("%*s%d%s%d",mp+i,tar,dam+i);
			if(tar[0]=='A'){
				hasall=1;
				for(int j=0;j<n;++j)
					for(int k=0;k<MAXM;++k)
						if(dp[j][k]!=-1&&k+mp[i]<MAXM)
							dp[j][k+mp[i]]=std::min(dp[j][k+mp[i]]==0?-1:dp[j][k+mp[i]],dp[j][k]-dam[i]);
			}
			else{
				for(int j=0;j<n;++j)
					for(int k=0;k<MAXM;++k)
						if(dp[j][k]!=-1&&k+mp[i]<MAXM)
							dp[j][k+mp[i]]=std::min(dp[j][k+mp[i]]==0?-1:dp[j][k+mp[i]],dp[j][k]-dam[i]);
				for(int j=n-1;j>0;--j)
					for(int k=0;k<MAXM;++k)
						if(dp[j][k]!=-1)
							dp[j-1][k]=std::min(dp[j-1][k]==0?-1:dp[j-1][k],dp[j][k]);
			}
		}
		long long ans=-1;
		if(!hasall)for(int i=0;i<MAXM;++i)if(dp[0][i]>=0)ans=std::max(ans,i);
		else for(int i=0;i<MAXM;++i)if(dp[n-1][i]>=0)ans=std::max(ans,i);
		printf("%lld\n",ans);
	}
	return 0;
}
