#include<cstdio>
int n,m,a[19],s[1<<19];
void dfs(int x,int t){
    if(x==m){
        s[t]++;
        return;
    }
    dfs(x+1,t);
    dfs(x+1,t|(1<<a[x]));
}
int main(){
    scanf("%d%d",&n,&m);
    for(int i=0;i<m;i++)scanf("%d",&a[i]);
    dfs(0,0);
    for(int i=0;i<(1<<m);i++){
        int t=0;
        for(int j=0;j<m;j++)if(i&(1<<j))t|=1<<a[j];
        printf("%d:",t);
        for(int j=0;j<m;j++)if(i&(1<<j))printf(" %d",a[j]);
        puts("");
    }
    return 0;
}
