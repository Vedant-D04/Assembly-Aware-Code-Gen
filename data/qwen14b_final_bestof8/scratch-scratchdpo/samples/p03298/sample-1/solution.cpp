#include<cstdio>
using namespace std;
int n,a[20],b[20];
long long f[20][20][20][20];
int main(){
	scanf("%d %s",&n,a+1);
	for(int i=1;i<=n;i++)b[i]=a[n+i];
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			for(int k=0;k<=i;k++)
				for(int l=0;l<=j;l++){
					f[i][j][k][l]=f[i-1][j][k][l]+(a[i]==b[j+l]);
					if(k)f[i][j][k][l]+=f[i-1][j-1][k-1][l];
					if(l)f[i][j][k][l]+=f[i-1][j-1][k][l-1];
					if(k&&l)f[i][j][k][l]-=f[i-1][j-1][k-1][l-1];
				}
	printf("%lld\n",f[n][n][n][n]);
	return 0;
}
