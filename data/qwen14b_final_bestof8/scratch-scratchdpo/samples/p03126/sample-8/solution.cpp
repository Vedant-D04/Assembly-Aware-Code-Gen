#include <cstdio>

int n,m;
int a[30][30];

int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++)scanf("%d",&a[i][0]);
    for(int i=1;i<=n;i++)for(int j=1;j<=a[i][0];j++)scanf("%d",&a[i][j]);

    int cnt=0;
    for(int i=1;i<=m;i++){
        int ok=1;
        for(int j=1;j<=n;j++){
            int flag=0;
            for(int k=1;k<=a[j][0];k++)if(a[j][k]==i){
                flag=1;break;
            }
            if(!flag){ok=0;break;}
        }
        if(ok)cnt++;
    }

    printf("%d",cnt);
}
