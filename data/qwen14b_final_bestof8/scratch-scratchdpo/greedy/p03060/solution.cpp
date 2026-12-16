#include<cstdio>
int n,v[21],c[21],f[1001];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&v[i]);
	for(int i=1;i<=n;i++)scanf("%d",&c[i]);
	for(int i=1;i<=n;i++)
		for(int j=50;j>=c[i];j--)
			f[j]=f[j]>f[j-c[i]]+v[i]?f[j]:f[j-c[i]]+v[i];
	int ans=-1e9;
	for(int i=1;i<=50;i++)ans=ans>f[i]-i?ans:f[i]-i;
	printf("%d",ans);
}
