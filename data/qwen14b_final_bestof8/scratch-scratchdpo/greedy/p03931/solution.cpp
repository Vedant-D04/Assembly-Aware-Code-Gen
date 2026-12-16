#include<cstdio>
using namespace std;
int n,k,a[105],f[105][256];
int main(){
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	f[0][0]=1;
	for(int i=1;i<=n;i++)
		for(int j=0;j<=255;j++)
			f[i][j]=(f[i-1][j]+f[i-1][j^a[i]])%1000000007;
	printf("%d\n",f[n][k]);
	return 0;
}
