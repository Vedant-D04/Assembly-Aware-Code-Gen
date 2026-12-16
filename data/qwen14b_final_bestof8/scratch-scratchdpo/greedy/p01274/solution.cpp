#include<cstdio>
#include<algorithm>
using namespace std;
int n,m,mp[105],dmg[105],h[105];
char t[105][20];
int dp[100005];
int main(){
	while(scanf("%d",&n),n){
		for(int i=1;i<=n;i++)scanf("%d",&h[i]);
		scanf("%d",&m);
		for(int i=1;i<=m;i++){
			scanf("%s%d%s%d",t[i],&mp[i],t[i],&dmg[i]);
		}
		for(int i=0;i<=100000;i++)dp[i]=1000000000;
		dp[0]=0;
		for(int i=1;i<=n;i++){
			for(int j=0;j<=100000;j++){
				if(dp[j]==1000000000)continue;
				for(int k=1;k<=m;k++){
					if(t[k][0]=='A'){
						int tmp=j+mp[k];
						if(tmp>100000)continue;
						dp[tmp]=min(dp[tmp],dp[j]+dmg[k]*i);
					}
					else{
						int tmp=j+mp[k];
						if(tmp>100000)continue;
						dp[tmp]=min(dp[tmp],dp[j]+max(0,h[i]-dmg[k]));
					}
				}
			}
		}
		int ans=1000000000;
		for(int i=1;i<=100000;i++){
			if(dp[i]<1000000000&&dp[i]>=h[n])ans=min(ans,i);
		}
		printf("%d\n",ans);
	}
	return 0;
}
