#include <cstdio>
#include <algorithm>
using namespace std;
int n,m,a[205][205],f[205][205];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++)
			scanf("%d",&a[i][j]);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++)
			f[i][j]=max(f[i-1][j],f[i][j-1])+a[i][j];
	printf("%d\n",f[n][m]);
	return 0;
}
