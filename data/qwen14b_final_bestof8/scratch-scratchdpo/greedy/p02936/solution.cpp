#include<cstdio>
#include<algorithm>
using namespace std;
const int maxn=2e5+10;
int n,m,a,b,rt[maxn],fa[maxn],sz[maxn],son[maxn],top[maxn],dfn[maxn],id[maxn],cnt;
void dfs1(int u,int f){
    fa[u]=f;sz[u]=1;son[u]=0;
    for(int i=rt[u];i;i=rt[i]){
        int v=fa[i];
        if(v==f)continue;
        dfs1(v,u);
        sz[u]+=sz[v];
        if(sz[v]>sz[son[u]])son[u]=v;
    }
}
void dfs2(int u,int t){
    top[u]=t;dfn[u]=++cnt;id[cnt]=u;
    if(son[u])dfs2(son[u],t);
    for(int i=rt[u];i;i=rt[i]){
        int v=fa[i];
        if(v==fa[u]||v==son[u])continue;
        dfs2(v,v);
    }
}
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<n;i++){
        scanf("%d%d",&a,&b);
        rt[a]=b;rt[b]=a;
    }
    dfs1(1,0);dfs2(1,1);
    while(m--){
        scanf("%d%d",&a,&b);
        int f=top[a];
        while(f!=top[b]){
            if(dfn[f]<dfn[b])swap(a,b);
            printf("%d ",b-a+1);
            a=fa[f];f=top[a];
        }
        if(dfn[a]<dfn[b])swap(a,b);
        printf("%d\n",b-a+1);
    }
    return 0;
}
