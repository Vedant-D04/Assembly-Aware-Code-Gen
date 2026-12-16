#include<cstdio>
#include<algorithm>
using namespace std;
int fa[100010],a[100010];
int find(int x){
    return fa[x]==x?x:fa[x]=find(fa[x]);
}
int main(){
    int n,m;
    scanf("%d%d",&n,&m);
    if(m==n-1){
        printf("0\n");
        return 0;
    }
    if(n-m>1){
        printf("Impossible\n");
        return 0;
    }
    for(int i=0;i<n;i++)scanf("%d",a+i),fa[i]=i;
    for(int i=1;i<=m;i++){
        int x,y;
        scanf("%d%d",&x,&y);
        int fx=find(x),fy=find(y);
        if(fx!=fy)fa[fy]=fx;
    }
    long long ans=0;
    int cnt=n-m;
    for(int i=0;i<n;i++){
        int fx=find(i);
        if(fx==i&&--cnt){
            ans+=a[i];
        }
    }
    printf("%lld\n",ans);
    return 0;
}
