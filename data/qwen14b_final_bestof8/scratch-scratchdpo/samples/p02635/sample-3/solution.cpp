#include<cstdio>
#include<algorithm>
using namespace std;
const int N=305,P=998244353;
int n,m,f[N][N],s[N];
int main(){
	scanf("%s%d",s+1,&m);
	n=strlen(s+1);
	for(int i=1;i<=n;++i)if(s[i]=='0')f[i][1]=1;
	for(int k=2;k<=m;++k){
		for(int i=1;i<n;++i){
			f[i][k]=(f[i][k-1]*2)%P;
			if(s[i]=='0'&&s[i+1]=='1')f[i][k]=(f[i][k]+f[i+1][k-1])%P;
		}
	}
	int ans=0;
	for(int i=1;i<=n;++i)ans=(ans+f[i][m])%P;
	printf("%d\n",ans);
	return 0;
}
