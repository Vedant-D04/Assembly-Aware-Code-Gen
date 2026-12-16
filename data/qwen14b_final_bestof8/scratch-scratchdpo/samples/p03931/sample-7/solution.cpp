#include<cstdio>
using namespace std;
int n,k,a[105],ans=0,MOD=1000000007;
void dfs(int now,int sum,int cnt){
	if(now==n+1){
		if(sum==k) ans=(ans+cnt)%MOD;
		return;
	}
	dfs(now+1,sum,cnt);
	dfs(now+1,sum^a[now],(cnt<<1)%MOD);
}
int main(){
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;i++) scanf("%d",&a[i]);
	dfs(1,0,1);
	printf("%d\n",ans);
	return 0;
}
