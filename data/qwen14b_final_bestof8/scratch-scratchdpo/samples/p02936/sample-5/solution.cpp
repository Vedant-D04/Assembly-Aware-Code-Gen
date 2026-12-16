#include <cstdio>
#include <cstring>
#include <algorithm>
#define N 200005
using namespace std;
int n,m,tot,head[N],to[N<<1],next[N<<1],tot1,head1[N],to1[N<<1],next1[N<<1],dfn[N],low[N],s[N],top[N],belong[N],id[N],ans[N];
bool vis[N];
inline void add(int a,int b)
{
    tot++;
    next[tot]=head[a];
    head[a]=tot;
    to[tot]=b;
}
inline void add1(int a,int b)
{
    tot1++;
    next1[tot1]=head1[a];
    head1[a]=tot1;
    to1[tot1]=b;
}
inline void dfs(int u)
{
    dfn[u]=low[u]=++tot;
    s[++top]=u;
    for(int i=head[u];i;i=next[i])
    {
        int v=to[i];
        if(!dfn[v])
        {
            dfs(v);
            low[u]=min(low[u],low[v]);
        }
        else
            low[u]=min(low[u],dfn[v]);
    }
    if(dfn[u]==low[u])
    {
        int v;
        do
        {
            v=s[top--];
            belong[v]=u;
            id[v]=++tot1;
        }while(u!=v);
    }
}
inline void dfs1(int u)
{
    vis[u]=1;
    for(int i=head1[u];i;i=next1[i])
    {
        int v=to1[i];
        if(!vis[v])
        {
            ans[v]+=ans[u];
            dfs1(v);
        }
    }
}
int main()
{
    scanf("%d%d",&n,&m);
    for(int i=1;i<n;i++)
    {
        int a,b;
        scanf("%d%d",&a,&b);
        add(a,b);
        add(b,a);
    }
    for(int i=1;i<=n;i++)
        if(!dfn[i])
            dfs(i);
    for(int i=1;i<=n;i++)
        for(int j=head[i];j;j=next[j])
        {
            int v=to[j];
            if(belong[i]!=belong[v])
                add1(belong[i],belong[v]);
        }
    for(int i=1;i<=m;i++)
    {
        int p,x;
        scanf("%d%d",&p,&x);
        ans[belong[p]]+=x;
    }
    memset(vis,0,sizeof(vis));
    for(int i=1;i<=n;i++)
        if(!vis[belong[i]])
            dfs1(belong[i]);
    for(int i=1;i<=n;i++)
        printf("%d ",ans[id[i]]);
    return 0;
}
