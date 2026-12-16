#include<cstdio>
using namespace std;
int n,q,fa[200005],to[200005],ne[200005],head[200005],tot=0,son[200005];
int top[200005],dfn[200005],size[200005],rankk[200005],tag[200005];
void add(int u,int v){
    to[++tot]=v;
    ne[tot]=head[u];
    head[u]=tot;
}
void dfs1(int u,int f){
    fa[u]=f; size[u]=1; son[u]=0; dfn[u]=rankk[u]=++tot;
    for(int i=head[u];i;i=ne[i]){
        int v=to[i];
        if(v==f) continue;
        dfs1(v,u);
        size[u]+=size[v];
        if(size[v]>size[son[u]]) son[u]=v;
    }
}
void dfs2(int u,int t){
    top[u]=t; rankk[u]=tot;
    if(son[u]) dfs2(son[u],t);
    for(int i=head[u];i;i=ne[i]){
        int v=to[i];
        if(v==fa[u]||v==son[u]) continue;
        dfs2(v,v);
    }
}
int LCA(int u,int v){
    while(top[u]!=top[v]){
        if(dfn[top[u]]<dfn[top[v]]) swap(u,v);
        u=fa[top[u]];
    }
    if(dfn[u]<dfn[v]) return u;
    else return v;
}
void update(int u,int v,int w){
    while(top[u]!=top[v]){
        if(dfn[top[u]]<dfn[top[v]]) swap(u,v);
        tag[top[u]]+=w;
        u=fa[top[u]];
    }
    if(dfn[u]<dfn[v]) swap(u,v);
    tag[u]+=w;
}
int query(int u){
    int res=0;
    while(top[u]!=1){
        res+=tag[top[u]];
        u=fa[top[u]];
    }
    res+=tag[u];
    return res;
}
int main(){
    scanf("%d%d",&n,&q);
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d%d",&u,&v);
        add(u,v); add(v,u);
    }
    dfs1(1,0); dfs2(1,1);
    for(int i=1;i<=q;i++){
        int u,v,w;
        scanf("%d%d",&u,&v);
        update(u,v,w);
    }
    for(int i=1;i<=n;i++){
        printf("%d ",query(i));
    }
    return 0;
}
