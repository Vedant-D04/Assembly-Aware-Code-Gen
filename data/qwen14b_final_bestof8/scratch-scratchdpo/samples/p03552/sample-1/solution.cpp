#include<cstdio>
int n,x,y,a[2001],f[2001][2001];
int main(){
	scanf("%d%d%d",&n,&x,&y);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=i;j++)
			f[i][j]=max(f[i-1][j]+(a[i]-x),f[i-1][j-1]+(a[i]-y));
	int ans=f[n][n];
	for(int i=1;i<=n;i++)
		for(int j=1;j<=i;j++)
			ans=min(ans,abs(f[i][j]-x));
	printf("%d\n",ans);
	return 0;
}
