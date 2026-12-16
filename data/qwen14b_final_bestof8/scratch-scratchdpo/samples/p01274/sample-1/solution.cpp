#include<cstdio>
#define INF 999999999
int n,m,k;
int hp[110],mp[110],damage[110];bool target[110];
int dp[110][110010];
int main(){
	while(scanf("%d",&n)&&n){
		for(int i=1;i<=n;++i)scanf("%d",hp+i);
		scanf("%d",&m);
		k=0;for(int i=1;i<=m;++i){
			char ch[20];scanf("%s%d%s%d",ch,mp+i+1,target+i+1,damage+i+1);
			if(damage[i+1])k++;
		}
		for(int i=0;i<=k;++i)dp[i][0]=0;
		for(int j=1;j<=100000;++j)dp[0][j]=INF;
		for(int i=1;i<=k;++i){
			for(int j=0;j<=100000;++j){
				dp[i][j]=dp[i-1][j];
				int cnt=0;
				for(int l=1;l<=n;++l)if(hp[l]>j)cnt++;
				if(cnt==0)continue;
				if(target[i+1]){
					for(int l=1;l<=n;++l){
						int h=hp[l]-damage[i+1];
						if(h<=0){
							int t=j+mp[i+1];
							if(t>=100000)break;
							dp[i][t]=min(dp[i][t],dp[i-1][j]);
						}
					}
				}else{
					int sum=0;
					for(int l=1;l<=n;++l)sum+=hp[l];
					sum-=damage[i+1]*cnt;
					if(sum<=0){
						int t=j+mp[i+1];
						if(t>=100000)break;
						dp[i][t]=min(dp[i][t],dp[i-1][j]);
					}
				}
			}
		}
		printf("%d\n",dp[k][100000]);
	}
}
