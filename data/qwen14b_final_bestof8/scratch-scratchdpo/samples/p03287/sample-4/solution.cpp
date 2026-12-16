#include<cstdio>
int n,m,a[100005],s[100005];
main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++){
		scanf("%d",a+i);
		s[i]=(s[i-1]+a[i])%m;
	}
	int ans=0,cnt[100005]={0};
	for(int i=0;i<=n;i++)
		ans+=cnt[s[i]]++;
	printf("%d\n",ans);
}
