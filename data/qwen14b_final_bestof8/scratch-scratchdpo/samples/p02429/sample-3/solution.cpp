#include<cstdio>
int a[18],n,m,ans;
void dfs(int x,int now){
    if(x==m){
        printf("%d:",now);
        for(int i=0;i<m;++i)if(now>>a[i]&1)printf(" %d",a[i]);
        putchar('\n');
        return;
    }
    dfs(x+1,now);
    dfs(x+1,now|(1<<a[x]));
}
int main(){
    scanf("%d%d",&n,&m);
    for(int i=0;i<m;++i)scanf("%d",&a[i]);
    dfs(0,0);
}
