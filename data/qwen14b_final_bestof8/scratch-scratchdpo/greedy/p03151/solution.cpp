#include<cstdio>
int n,a[100005],b[100005],s,t;
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d%d",a+i,b+i);
		s+=a[i];
		t+=b[i];
	}
	if(s<t){puts("-1");return 0;}
	int ans=0;
	for(int i=1;i<=n;++i)
		if(a[i]<b[i])ans+=b[i]-a[i];
	printf("%d\n",ans);
	return 0;
}
