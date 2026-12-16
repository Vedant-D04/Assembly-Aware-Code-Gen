#include<cstdio>
const int MOD=1000000007;
int n,T,ans=1;
int main(){
	scanf("%d%d",&n,&T);
	for(int i=1,x;i<=n;++i){
		scanf("%d",&x);
		if(i==1)continue;
		int t=x-ans;
		if(t>0)t=T+1;
		ans=(long long)ans*t%MOD;
	}
	printf("%d",ans);
	return 0;
}
