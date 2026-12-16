#include<cstdio>
using namespace std;
typedef long long ll;
const int N=1e5+10,M=1e5+10;
int n,m,R,x[N],y[N],a,b;
ll ans;
struct node{
    int l,r;
}tr[N<<2];
inline void pushup(int u){
    tr[u].l=min(tr[u<<1].l,tr[u<<1|1].l);
    tr[u].r=max(tr[u<<1].r,tr[u<<1|1].r);
}
inline void build(int u,int l,int r){
    tr[u]={l,r};
    if(l==r)return;
    int mid=l+r>>1;
    build(u<<1,l,mid);build(u<<1|1,mid+1,r);
}
inline int query(int u,int L,int R){
    if(L<=tr[u].l&&tr[u].r<=R)return R-L+1;
    int res=0;
    int mid=tr[u].l+tr[u].r>>1;
    if(mid>=L)res+=query(u<<1,L,R);
    if(mid<R)res+=query(u<<1|1,L,R);
    return res;
}
int main(){
    while(scanf("%d%d%d",&n,&m,&R)!=EOF){
        if(n==0&&m==0)break;
        ans=0;
        for(int i=1;i<=n;i++){
            scanf("%d%d",&x[i],&y[i]);
            x[i]-=R;y[i]-=R;
        }
        for(int i=1;i<=m;i++){
            scanf("%d%d",&a,&b);
            a-=R;b-=R;
            int l=max(0,a-R),r=min(n-1,a+R);
            if(l>r)continue;
            int L=max(x[l],a-R);int R=min(x[r],a+R);
            if(L>R)continue;
            ans+=query(1,L,R);
        }
        printf("%lld\n",ans);
    }
}
