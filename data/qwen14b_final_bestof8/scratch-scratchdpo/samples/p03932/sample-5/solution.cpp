#include<cstdio>
int h,w;
int a[201][201];
int dp[201][201][201];
int main(){
    scanf("%d%d",&h,&w);
    for(int i=1;i<=h;i++){
        for(int j=1;j<=w;j++){
            scanf("%d",&a[i][j]);
        }
    }
    dp[1][1][1]=a[1][1];
    for(int i=1;i<=h;i++){
        for(int j=1;j<=w;j++){
            for(int k=1;k<=w;k++){
                if(i>1){
                    dp[i][j][k]=dp[i-1][j][k];
                }
                if(j>1){
                    dp[i][j][k]=fmax(dp[i][j][k],dp[i][j-1][k]);
                }
                if(k>1){
                    dp[i][j][k]=fmax(dp[i][j][k],dp[i][j][k-1]);
                }
                if(i<h){
                    dp[i+1][j][k]=fmax(dp[i+1][j][k],dp[i][j][k]+a[i+1][j]);
                }
                if(j<w){
                    dp[i][j+1][k]=fmax(dp[i][j+1][k],dp[i][j][k]+a[i][j+1]);
                }
                if(k<w){
                    dp[i][j][k+1]=fmax(dp[i][j][k+1],dp[i][j][k]+a[i][j]);
                }
            }
        }
    }
    printf("%d\n",dp[h][w][w]);
}
