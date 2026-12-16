#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
const int N=205,M=1005,P=1000000007;
int mp[N][N],a[N][N],h,w,n,m,s,t,dis[N*N],hd[N*N],nx[M],to[M],v[M],vis[N*N];
void addedge(int u,int v,int w){
    nx[++n]=hd[u];hd[u]=n;to[n]=v;v[n]=w;
}
void spfa(){
    memset(dis,0x3f,sizeof(dis));queue<int> q;
    q.push(s);dis[s]=0;
    while(!q.empty()){
        int u=q.front();q.pop();vis[u]=0;
        for(int i=hd[u];i;i=nx[i]){
            int v=to[i],w=v[i];
            if(dis[v]>dis[u]+w){
                dis[v]=dis[u]+w;
                if(!vis[v])vis[v]=1,q.push(v);
            }
        }
    }
}
int main(){
    scanf("%d%d",&h,&w);
    for(int i=0;i<=9;i++)
        for(int j=0;j<=9;j++)scanf("%d",&mp[i][j]);
    s=h*w+1;t=s+1;
    for(int i=1;i<=h;i++)
        for(int j=1;j<=w;j++){
            scanf("%d",&a[i][j]);
            if(a[i][j]!=-1){
                addedge(s,i*h+j,0);
                for(int k=0;k<=9;k++)
                    addedge(i*h+j,t,mp[a[i][j]][k]);
            }
        }
    n=0;spfa();
    printf("%d\n",dis[t]);
    return 0;
}
