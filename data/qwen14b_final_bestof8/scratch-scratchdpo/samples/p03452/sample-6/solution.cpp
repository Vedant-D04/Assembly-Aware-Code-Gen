#include<cstdio>
const int maxn=100005;
int fa[maxn];
int getf(int x){
    if(fa[x]==0)return x;
    else return fa[x]=getf(fa[x]);
}
int main(){
    int n,m;
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++){
        fa[i]=i;
    }
    while(m--){
        int l,r,d;
        scanf("%d%d%d",&l,&r,&d);
        int a=getf(l),b=getf(r);
        if(a==b){
            puts("No");
            return 0;
        }else{
            fa[b]=a;
        }
    }
    puts("Yes");
    return 0;
}
