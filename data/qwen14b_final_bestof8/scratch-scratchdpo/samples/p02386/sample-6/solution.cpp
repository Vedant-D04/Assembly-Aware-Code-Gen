#include <cstdio>
int n,d[100][6],c[100][24];
void r(int i,int t){
    if(i==6){c[n][t]=1;return;}
    for(int j=0;j<6;++j){
        if(j==i||j==(i+1)%6||j==(i+4)%6)continue;
        int x=d[n][i];
        d[n][i]=d[n][j];
        d[n][j]=x;
        r(i+1,t|(1<<j));
        x=d[n][i];
        d[n][i]=d[n][j];
        d[n][j]=x;
    }
}
int main(){
    scanf("%d",&n);
    for(int i=0;i<n;++i){
        for(int j=0;j<6;++j)scanf("%d",d[i]+j);
        r(0,0);
    }
    for(int i=0;i<n-1;++i)
        for(int j=i+1;j<n;++j)
            for(int k=0;k<24;++k)
                if(c[i][k]==1&&c[j][k]==1){
                    printf("No");
                    return 0;
                }
    printf("Yes");
}
