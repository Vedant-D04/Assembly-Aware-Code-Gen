#include<cstdio>
int n,m,a[36],b[36];
long long f[36][36][36][36];
int main(){
	scanf("%d%s",&n,a+1);
	for(int i=1;i<=n;++i)b[i]=a[n+i+1];
	m=n*2;
	f[0][0][0][0]=1;
	for(int i=1;i<=m;++i)
		for(int j=0;j<=i;++j)
			for(int k=0;k<=i;++k)
				for(int l=0;l<=i;++l){
					if(j)f[j][k][l][i]=f[j-1][k][l][i-1];
					if(k)f[j][k][l][i]+=f[j][k-1][l][i-1];
					if(l)f[j][k][l][i]+=f[j][k][l-1][i-1];
					if(a[i]==b[m-i+1]&&j==k&&k==l)f[j][k][l][i]+=f[j-1][k-1][l-1][i-1];
				}
	printf("%lld\n",f[n][n][n][m]);
	return 0;
}
