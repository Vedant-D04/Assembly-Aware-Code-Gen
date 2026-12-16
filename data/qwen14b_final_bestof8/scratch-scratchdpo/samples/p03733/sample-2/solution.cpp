#include<cstdio>
int main(){
	int n,t;
	long long ans=0;
	scanf("%d%d",&n,&t);
	int pre;
	scanf("%d",&pre);
	ans+=t;
	for(int i=1;i<n;i++){
		int now;
		scanf("%d",&now);
		if(now-pre<t)ans+=(t-(now-pre));
		else ans+=t;
		pre=now;
	}
	printf("%lld",ans);
	return 0;
}
