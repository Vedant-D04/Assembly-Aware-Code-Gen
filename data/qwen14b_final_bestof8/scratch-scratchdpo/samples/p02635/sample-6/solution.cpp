#include<cstdio>
using namespace std;
int n,m,c[305][305],d[305];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)c[i][i]=1;
	for(int i=1;i<=n-1;i++)c[i+1][i]=1;
	for(int i=2;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			c[j][i]=(c[j-1][i]+c[j-1][i-1])%998244353;
	for(int i=1;i<=n;i++){
		int x=0,y=0;
		for(int j=1;j<=i;j++)
			if(j&1)x++;
			else y++;
		d[i]=1LL*c[x+y][x]*c[x+y][y]%998244353;
	}
	int ans=0;
	for(int i=0;i<=n;i++)
		ans=(ans+d[i]*c[n][i])%998244353;
	printf("%d\n",ans);
	return 0;
}
