#include<cstdio>
int n,a[100005],b[100005],s,t;
int main(){
	scanf("%d",&n);
	for(int i=0;i<n;++i)scanf("%d%d",a+i,b+i),s+=a[i],t+=b[i];
	if(t>s)return printf("-1\n"),0;
	int ans=0;
	for(int i=0;i<n;++i)if(a[i]>b[i])ans+=(a[i]-b[i]),a[i]=b[i];
	printf("%d\n",ans);
	return 0;
}
