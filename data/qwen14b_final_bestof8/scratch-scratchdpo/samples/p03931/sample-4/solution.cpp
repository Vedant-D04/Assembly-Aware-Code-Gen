#include<cstdio>
#include<algorithm>
using namespace std;
const int MOD=1e9+7;
int n,a[105],k;
long long f[105][256];
int main(){
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	f[0][0]=1;
	for(int i=1;i<=n;i++){
		for(int j=0;j<256;j++)
			f[i][j]=(f[i-1][j]+f[i-1][j^a[i]])%MOD;
	}
	printf("%lld\n",f[n][k]);
	return 0;
}
