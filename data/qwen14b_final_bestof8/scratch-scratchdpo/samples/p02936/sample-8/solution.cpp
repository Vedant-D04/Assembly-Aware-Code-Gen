#include<cstdio>
const int N=2e5+5;
int n,m,hd[N],nxt[N*2],to[N*2],id;
int f[N],vis[N];
void add(int u,int v){
    nxt[++id]=hd[u];hd[u]=id;to[id]=v;
}
void dfs(int x){
    vis[x]=1;
    for(int i=hd[x];i;i=nxt[i]){
        int y=to[i];
        if(vis[y]) continue;
        f[y]=f[x]+1;
        dfs(y);
    }
}
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<n;i++){
        int x,y;scanf("%d%d",&x,&y);
        add(x,y);add(y,x);
    }
    dfs(1);
    int mx=0;
    for(int i=1;i<=n;i++)mx=f[i]>mx?f[i]:mx;
    int cnt[mx+1];
    memset(cnt,0,sizeof(cnt));
    for(int i=1;i<=m;i++){
        int x,d;scanf("%d%d",&x,&d);
        cnt[f[x]]+=d;
    }
    for(int i=mx;i>=0;i--)cnt[i-1]+=cnt[i];
    for(int i=1;i<=n;i++)printf("%d ",cnt[f[i]]);
    return 0;
}
