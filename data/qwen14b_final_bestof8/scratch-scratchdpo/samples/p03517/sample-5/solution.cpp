#include<cstdio>
#include<algorithm>
using namespace std;
int n,m,k,c[100005],f[100005],g[100005],h[100005],e[100005][3];
bool cmp(int x,int y){return e[x][2]<e[y][2];}
int main(){
	scanf("%d%d%d",&n,&m,&k);
	for(int i=1;i<=n;++i)scanf("%d",&c[i]);
	for(int i=1;i<=m;++i)scanf("%d%d%d",&e[i][0],&e[i][1],&e[i][2]),h[i]=i;
	sort(h+1,h+m+1,cmp);
	for(int i=1;i<=m;++i){
		int x=e[h[i]][0],y=e[h[i]][1],z=e[h[i]][2];
		if(c[x]==0)c[x]=++k;
		if(c[y]==0)c[y]=++k;
		if(c[x]==c[y])continue;
		x=c[x],y=c[y];
		if(f[x]!=f[y]){
			g[f[x]]=f[g[f[x]]];
			g[f[y]]=f[g[f[y]]];
			if(g[f[x]]==f[x])g[f[x]]=f[y];
			else g[f[y]]=f[x];
			f[x]=f[y]=f[g[f[x]]];
			e[i][2]-=z;
		}
	}
	int ans=0;
	for(int i=1;i<=m;++i)
		if(e[i][2]<0)ans-=e[i][2];
	for(int i=1;i<=k;++i)if(f[i]!=f[f[i]]){printf("-1");return 0;}
	printf("%d",ans);
	return 0;
}
