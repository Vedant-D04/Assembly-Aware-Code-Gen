#include <stdio.h>
int T[19],a,n,k,d;
void dfs(int i,int v){
    if(i==k){
        printf("%d:",v);
        for(int j=0;j<k;j++)if(T[j]&v)printf(" %d",T[j]);
        printf("\n");
    }else{
        dfs(i+1,v);
        dfs(i+1,v|T[i]);
    }
}
int main(){
    scanf("%d%d",&n,&k);
    for(int i=0;i<k;i++)scanf("%d",&T[i]);
    dfs(0,0);
    return 0;
}
