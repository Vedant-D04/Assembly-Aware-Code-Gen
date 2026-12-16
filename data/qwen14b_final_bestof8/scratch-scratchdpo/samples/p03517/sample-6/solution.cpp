#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <algorithm>
using namespace std;
int n,m,k;
int c[100010];
int fa[100010];
struct edge{
	int u,v,w;
}e[100010];
bool cmp(edge a,edge b){
	return a.w<b.w;
}
int find(int x){
	if(fa[x]==x)return x;
	return fa[x]=find(fa[x]);
}
int main(){
	scanf("%d%d%d",&n,&m,&k);
	for(int i=1;i<=n;i++)scanf("%d",&c[i]);
	for(int i=1;i<=m;i++)scanf("%d%d%d",&e[i].u,&e[i].v,&e[i].w);
	sort(e+1,e+m+1,cmp);
	for(int i=1;i<=k;i++)fa[i]=i;
	int cnt=0,ans=0;
	for(int i=1;i<=m;i++){
		int f1=find(c[e[i].u]),f2=find(c[e[i].v]);
		if(f1==0)f1=e[i].u;
		if(f2==0)f2=e[i].v;
		if(f1!=f2){
			fa[f1]=f2;
			cnt++;
			ans+=e[i].w;
		}
	}
	for(int i=1;i<=n;i++){
		if(c[i]!=0&&find(c[i])!=find(1)){
			printf("-1\n");
			return 0;
		}
	}
	if(cnt!=k-1)printf("-1\n");
	else printf("%d\n",ans);
	return 0;
}
