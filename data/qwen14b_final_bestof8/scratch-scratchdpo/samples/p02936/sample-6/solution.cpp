#include<stdio.h>
#define MAXN 200005
int head[MAXN],nxt[MAXN],to[MAXN],tot;
int dfn[MAXN],low[MAXN],top[MAXN],son[MAXN],id[MAXN],fa[MAXN],sz[MAXN];
int pos[MAXN],val[MAXN];
int q[maxn],h,t;
int cnt=0;
void add(int u,int v)
{
	nxt[++tot]=head[u];
	head[u]=tot;
	to[tot]=v;
}
void dfs1(int u,int f)
{
	fa[u]=f;
	sz[u]=1;
	for(int i=head[u];i;i=nxt[i])
	{
		int v=to[i];
		if(v==f) continue;
		dfs1(v,u);
		sz[u]+=sz[v];
		if(sz[v]>sz[son[u]]) son[u]=v;
	}
}
void dfs2(int u,int t)
{
	top[u]=t;
	id[u]=++cnt;
	pos[cnt]=u;
	low[u]=cnt;
	if(son[u]) dfs2(son[u],t);
	for(int i=head[u];i;i=nxt[i])
	{
		int v=to[i];
		if(v==fa[u]||v==son[u]) continue;
		dfs2(v,v);
		low[u]=min(low[u],low[v]);
	}
}
void add_range(int l,int r,int v)
{
	q[++h]=l;val[h]=v;
	q[++h]=r+1;val[h]=-v;
}
int main()
{
	int n,q;
	scanf("%d%d",&n,&q);
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		add(u,v);add(v,u);
	}
	dfs1(1,0);
	dfs2(1,1);
	for(int i=1;i<=q;i++)
	{
		int p,x;
		scanf("%d%d",&p,&x);
		add_range(id[p],id[p]+sz[p]-1,x);
	}
	for(int i=1;i<=n;i++)
	{
		int ans=0;
		int now=i;
		while(now)
		{
			ans+=val[id[now]];
			now=fa[top[now]];
		}
		printf("%d ",ans);
	}
	return 0;
}
