#include<cstdio>
int n,x,y,a[2005],f[2005][2005];
int main(){
	scanf("%d%d%d",&n,&x,&y);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=n;i>=1;i--)for(int j=i;j<=n;j++){
		f[i][j]=max(a[j]-y,f[i+1][j-1]);
		if(i<n)f[i][j]=max(f[i][j],f[i+1][j]-x);
	}
	printf("%d\n",f[1][n]);
	return 0;
}
