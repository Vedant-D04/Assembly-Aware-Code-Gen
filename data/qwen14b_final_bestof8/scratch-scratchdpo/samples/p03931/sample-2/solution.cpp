#include <cstdio>
#define MOD 1000000007
int a[105],f[105][256],n,k;
int main(){
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;++i)scanf("%d",a+i),f[i][a[i]]=1;
	for(int i=1;i<=n;++i)
		for(int j=0;j<256;++j)
			for(int l=1;l<=n;++l)
				f[i][j^a[l]]=(f[i][j^a[l]]+f[i-1][j])%MOD;
	printf("%d\n",f[n][k]);
	return 0;
}
