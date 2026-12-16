#include <stdio.h>

int n,k;
int s[110],b[110][110];
char ans[10];

void dfs(int x,int sum){
    if(x==k){
        if(sum<=s[x])sprintf(ans,"Yes");
        return;
    }
    for(int i=0;i<=s[x];i++){
        int tmp=s[x];
        s[x]=i;
        dfs(x+1,sum-(tmp-i)*b[n][x]);
        s[x]=tmp;
    }
}

int main(){
    while(1){
        scanf("%d%d",&n,&k);
        if(n==0&&k==0)break;
        for(int i=1;i<=k;i++)scanf("%d",&s[i]);
        for(int i=1;i<=n-1;i++)
            for(int j=1;j<=k;j++)scanf("%d",&b[i][j]);
        for(int i=1;i<=k;i++)b[n][i]=s[i];
        sprintf(ans,"No");
        dfs(1,n);
        printf("%s\n",ans);
    }
}
