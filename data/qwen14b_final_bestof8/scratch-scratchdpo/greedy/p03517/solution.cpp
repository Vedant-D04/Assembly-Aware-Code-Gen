#include<cstdio>
#include<algorithm>
using namespace std;
int n,m,k,c[100005],fa[100005];
struct node{
	int u,v,w;
}e[100005];
bool cmp(node a,node b){
	return a.w<b.w;
}
int find(int x){
	if(fa[x]!=x)fa[x]=find(fa[x]);
	return fa[x];
}
int main(){
	scanf("%d%d%d",&n,&m,&k);
	for(int i=1;i<=n;i++)scanf("%d",&c[i]),fa[i]=i;
	for(int i=1;i<=m;i++)scanf("%d%d%d",&e[i].u,&e[i].v,&e[i].w);
	sort(e+1,e+m+1,cmp);
	int ans=0,num=0;
	for(int i=1;i<=m;i++){
		int fu=find(c[e[i].u]),fv=find(c[e[i].v]);
		if(fu==0)fu=find(e[i].u);
		if(fv==0)fv=find(e[i].v);
		if(fu!=fv){
			fa[fu]=fv;
			ans+=e[i].w;
			num++;
			if(num==k-1)break;
		}
	}
	if(num!=k-1)printf("-1\n");
	else printf("%d\n",ans);
	return 0;
}
