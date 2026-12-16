#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
int n,m,a[200][200];
ll f[200][200],ans;
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++)
			scanf("%d",a[i]+j);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++)
			f[i][j]=max(f[i-1][j],f[i][j-1])+a[i][j];
	ans=f[n][m];
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++)
			ans=max(ans,f[n][j]-a[i][j]+f[i][m]);
	printf("%lld\n",ans);
	return 0;
}
