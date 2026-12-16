#include <cstdio>
int n,m,a[30][30],ans=0,t;
bool f[30];
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++){
        scanf("%d",&t);
        for(int j=1;j<=t;j++)scanf("%d",&a[i][j]);
    }
    for(int i=1;i<=m;i++){
        memset(f,0,sizeof(f));
        for(int j=1;j<=n;j++)
            for(int k=1;k<=30;k++)
                if(a[j][k]==i)f[j]=1;
        int cnt=0;
        for(int j=1;j<=n;j++)if(f[j])cnt++;
        if(cnt==n)ans++;
    }
    printf("%d\n",ans);
    return 0;
}
