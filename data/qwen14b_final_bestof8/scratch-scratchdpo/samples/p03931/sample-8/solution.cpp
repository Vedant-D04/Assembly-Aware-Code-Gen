#include<cstdio>
#include<algorithm>
using namespace std;
int n,m,a[105],f[105][256];
const int P=1000000007;
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]),f[1][a[i]]=1;
	for(int i=1;i<n;i++)
		for(int j=1;j<=n;j++)
			for(int k=0;k<256;k++)
				f[j+1][(k^a[j])]=((long long)f[j+1][(k^a[j])]+f[j][k])%P;
	printf("%d\n",f[n][m]);
	return 0;
}
