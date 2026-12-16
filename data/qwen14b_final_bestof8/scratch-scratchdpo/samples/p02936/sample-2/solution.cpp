#include<cstdio>
#include<cstring>
#include<cstdlib>
#include<algorithm>
#define LL long long
using namespace std;
int n,m,head[200005],tot;
struct node{
	int to,nxt;
}edge[400005];
inline void add(int x,int y){
	edge[++tot].to=y;edge[tot].nxt=head[x];head[x]=tot;
}
int size[200005],fa[200005],son[200005];
inline void dfs1(int x,int f){
	size[x]=1;fa[x]=f;
	for(int i=head[x];i;i=edge[i].nxt){
		int to=edge[i].to;
		if(to==f)continue;
		dfs1(to,x);
		size[x]+=size[to];
		if(size[to]>size[son[x]])son[x]=to;
	}
}
int top[200005],id[200005],rk[200005],cnt;
inline void dfs2(int x,int t){
	top[x]=t;id[x]=++cnt;rk[cnt]=x;
	if(son[x])dfs2(son[x],t);
	for(int i=head[x];i;i=edge[i].nxt){
		int to=edge[i].to;
		if(to==fa[x]||to==son[x])continue;
		dfs2(to,to);
	}
}
int val[200005],tag[200005];
inline void pushdown(int x){
	if(tag[x]){
		val[x]+=tag[x];
		if(son[x]){
			tag[son[x]]+=tag[x];
			tag[top[x]==top[rk[id[son[x]]+size[son[x]]-1]]+=tag[x];
		}
		tag[x]=0;
	}
}
inline void add(int x,int y,int z){
	while(top[x]!=top[y]){
		if(id[x]<id[y])swap(x,y);
		add(id[top[x]],id[x],z);
		x=fa[top[x]];
	}
	if(id[x]>id[y])swap(x,y);
	add(id[y]+1,id[x],z);
}
inline int query(int x){
	int ret=0;
	while(top[x]!=1){
		ret+=val[x];
		x=fa[top[x]];
	}
	ret+=val[x];
	return ret;
}
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<n;i++){
		int x,y;
		scanf("%d%d",&x,&y);
		add(x,y);add(y,x);
	}
	dfs1(1,0);dfs2(1,1);
	for(int i=1;i<=m;i++){
		int p,x;
		scanf("%d%d",&p,&x);
		add(p,n,x);
	}
	for(int i=1;i<=n;i++)pushdown(i);
	for(int i=1;i<=n;i++)printf("%d ",query(i));
	return 0;
}
