#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int h,w;
    cin >> h >> w;
    vector<vector<int>> c(10,vector<int>(10));
    for(int i = 0;i<10;++i){
        for(int j = 0;j<10;++j){
            cin >> c[i][j];
        }
    }
    vector<vector<int>> a(h+1,vector<int>(w+1,-1));
    for(int i = 1;i<=h;++i){
        for(int j = 1;j<=w;++j){
            cin >> a[i][j];
        }
    }
    vector<vector<long long>> dp(h+1,vector<long long>(w+1,1e18));
    dp[0][0] = 0;
    for(int i = 0;i<=h;++i){
        for(int j = 0;j<=w;++j){
            if(i==0&&j==0) continue;
            if(a[i][j]==-1) continue;
            if(i>0){
                dp[i][j] = min(dp[i][j],dp[i-1][j]+c[a[i][j]][1]);
            }
            if(j>0){
                dp[i][j] = min(dp[i][j],dp[i][j-1]+c[a[i][j]][1]);
            }
        }
    }
    cout << dp[h][w] << "\n";
}
