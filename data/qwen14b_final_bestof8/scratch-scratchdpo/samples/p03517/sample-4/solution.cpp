#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
int n,m,k,c[100005],fa[100005];
struct node{
	int from,to,next,w;
}edge[200005];
int head[100005],tot=0;
void add(int u,int v,int w){
	edge[++tot].from=u;
	edge[tot].to=v;
	edge[tot].w=w;
	edge[tot].next=head[u];
	head[u]=tot;
}
int find(int x){
	return fa[x]==x?x:fa[x]=find(fa[x]);
}
bool cmp(node a,node b){
	return a.w<b.w;
}
int main(){
	scanf("%d%d%d",&n,&m,&k);
	for(int i=1;i<=n;i++)
		scanf("%d",&c[i]);
	for(int i=1;i<=m;i++){
		int u,v,w;
		scanf("%d%d%d",&u,&v,&w);
		add(u,v,w);
		add(v,u,w);
	}
	for(int i=1;i<=k;i++)
		fa[i]=i;
	int ans=0,num=0;
	for(int i=1;i<=tot;i++){
		int u=edge[i].from,v=edge[i].to,w=edge[i].w;
		if(c[u]==0)
			c[u]=find(v);
		else if(c[v]==0)
			c[v]=find(u);
		else{
			int fu=find(c[u]),fv=find(c[v]);
			if(fu!=fv){
				fa[fv]=fu;
				ans+=w;
				num++;
			}
		}
	}
	int cnt=0;
	for(int i=1;i<=k;i++)
		if(fa[i]==i)
			cnt++;
	if(num==k-1)
		printf("%d\n",ans);
	else
		printf("-1\n");
	return 0;
}
