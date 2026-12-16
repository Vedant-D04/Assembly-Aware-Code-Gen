#include<cstdio>
using namespace std;
#define N 100005
int n,m,k,a[N],fa[N];
long long ans;
struct node{
    int x,y,c;
}p[N];
inline int find(int x){
    if(fa[x]==x) return fa[x];
    return fa[x]=find(fa[x]);
}
inline void join(int x,int y){
    fa[find(x)]=find(y);
}
int main(){
    scanf("%d%d%d",&n,&m,&k);
    for(int i=1;i<=n;++i) scanf("%d",&a[i]);
    for(int i=1;i<=m;++i) scanf("%d%d%d",&p[i].x,&p[i].y,&p[i].c);
    for(int i=1;i<=k;++i) fa[i]=i;
    for(int i=1;i<=m;++i){
        if(a[p[i].x]==0 && a[p[i].y]==0){
            if(find(p[i].c)==p[i].c){
                --k;
                join(p[i].c,a[p[i].x]=a[p[i].y]=p[i].c);
            }
        }
        else if(a[p[i].x]!=0 && a[p[i].y]==0) a[p[i].y]=a[p[i].x];
        else if(a[p[i].x]==0 && a[p[i].y]!=0) a[p[i].x]=a[p[i].y];
        else if(a[p[i].x]!=0 && a[p[i].y]!=0){
            if(a[p[i].x]!=a[p[i].y]){
                ans+=p[i].c;
                int x=a[p[i].x],y=a[p[i].y];
                if(find(x)!=find(y)){
                    --k;
                    join(x,y);
                }
            }
        }
    }
    if(k!=1) printf("-1");
    else printf("%lld",ans);
}
