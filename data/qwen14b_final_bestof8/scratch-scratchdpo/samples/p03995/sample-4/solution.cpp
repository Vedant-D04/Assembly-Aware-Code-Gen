#include<stdio.h>
int r,c,n,ans=1;
long long f[100005],g[100005];
int main(){
	scanf("%d%d%d",&r,&c,&n);
	for(int i=1;i<=n;i++){
		int x,y;
		long long z;
		scanf("%d%d%lld",&x,&y,&z);
		if(x&1){
			if(y&1)f[x]=f[x]^z;
			else g[x]=g[x]^z;
		}
		else{
			if(y&1)g[x]=g[x]^z;
			else f[x]=f[x]^z;
		}
	}
	for(int i=2;i<=r;i++)if(f[i]!=f[i-1])ans=0;
	for(int i=2;i<=c;i++)if(g[i]!=g[i-1])ans=0;
	if(ans)printf("Yes");
	else printf("No");
	return 0;
}
