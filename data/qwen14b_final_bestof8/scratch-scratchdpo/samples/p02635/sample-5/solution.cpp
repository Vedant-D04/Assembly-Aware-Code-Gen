#include<cstdio>
#define LL long long
#define mod 998244353
int n,m,x,y;
char s[310];
LL f[310][310],g[310][310];
int main(){
	scanf("%s%d",s+1,&m);
	n=strlen(s+1);
	for(int i=1;i<=n;++i){
		f[i][i]=1;
		if(s[i]=='0')x++;
		else y++;
	}
	for(int i=n-1;i>=1;--i)
		for(int j=i+1;j<=n;++j){
			f[i][j]=(f[i+1][j]+f[i][j-1])%mod;
			if(s[i]=='0'&&s[j]=='1'){
				f[i][j]=(f[i][j]+f[i+1][j-1]*(x-1))%mod;
				f[i][j]=(f[i][j]+f[i][j-1]*(y-1))%mod;
			}
		}
	for(int i=1;i<=n;++i)
		g[i][i]=1;
	for(int i=n-1;i>=1;--i)
		for(int j=i+1;j<=n;++j){
			g[i][j]=(g[i+1][j]+g[i][j-1])%mod;
			if(s[i]=='0'&&s[j]=='1'){
				g[i][j]=(g[i][j]+g[i+1][j-1]*(x-1))%mod;
				g[i][j]=(g[i][j]+g[i][j-1]*(y-1))%mod;
			}
			g[i][j]=(g[i][j]*2)%mod;
		}
	if(m==0){printf("%lld\n",f[1][n]);return 0;}
	if(n==1){printf("1\n");return 0;}
	LL ans=f[1][n],ans1=0;
	for(int i=1;i<=n-1;++i){
		ans1=(ans1+(g[1][i]*g[i+1][n]))%mod;
		ans1=(ans1+(g[1][i]*f[i+1][n]))%mod;
		ans1=(ans1+(f[1][i]*g[i+1][n]))%mod;
	}
	printf("%lld\n",(ans+ans1*(((LL)m*(m-1)/2)%mod))%mod);
	return 0;
}
