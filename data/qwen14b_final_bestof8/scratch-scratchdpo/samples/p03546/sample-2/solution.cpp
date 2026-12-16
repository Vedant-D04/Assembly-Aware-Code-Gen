#include <cstdio>
using namespace std;
int n,m,i,j,ans,x,y;
long long f[1<<21][10],c[11][11],a[201][201];
int main()
{
	scanf("%d%d",&n,&m);
	for(i=0;i<10;++i)
		for(j=0;j<10;++j)
			scanf("%lld",&c[i][j]);
	for(i=1;i<=n;++i)
		for(j=1;j<=m;++j)
			scanf("%d",&a[i][j]);
	for(i=0;i<(1<<(n*m));++i)
	{
		ans=1e9;
		for(j=0;j<10;++j)
			f[i][j]=1e18;
		for(j=0;j<n*m;++j)
			if(i&(1<<j))
			{
				x=j/m+1;y=j%m+1;
				if(a[x][y]!=-1)
				{
					for(ans=1e9,k=0;k<10;++k)
						if(f[i-(1<<j)][k]+c[k][a[x][y]]<ans)
							ans=f[i-(1<<j)][k]+c[k][a[x][y]];
					f[i][a[x][y]]=ans;
				}
			}
			else
				for(k=0;k<10;++k)
					f[i][k]=min(f[i][k],f[i][k]);
	}
	ans=1e18;
	for(i=0;i<10;++i)
		ans=min(ans,f[(1<<(n*m))-1][i]);
	printf("%lld\n",ans);
	return 0;
}
