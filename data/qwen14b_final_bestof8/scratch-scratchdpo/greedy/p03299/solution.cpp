#include<cstdio>
using namespace std;
int n,h[105],f[105][105],mod=1000000007;
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&h[i]);
	f[1][0]=1;
	for(int i=1;i<=n;i++)
		for(int j=0;j<h[i];j++)
			for(int k=0;k<=min(j,h[i+1]-1);k++)
				f[i][j]=(f[i][j]+f[i-1][k]*((j-k>=0&&j-k<=1)?1:2)*((h[i+1]-1-k>=0&&h[i+1]-1-k<=1)?1:2))%mod;
	int ans=0;
	for(int i=0;i<h[n];i++)ans=(ans+f[n][i])%mod;
	printf("%d\n",ans);
	return 0;
}
