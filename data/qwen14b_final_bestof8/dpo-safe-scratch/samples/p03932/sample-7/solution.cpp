#include <bits/stdc++.h>
using namespace std;

int main(){
    int H,W;
    cin >> H >> W;
    vector<vector<int>> a(H,vector<int>(W));
    for(int i=0;i<H;++i){
        for(int j=0;j<W;++j){
            cin >> a[i][j];
        }
    }
    vector<vector<int>> dp(H,vector<int>(W,0));
    dp[0][0] = a[0][0];
    for(int i=0;i<H;++i){
        for(int j=0;j<W;++j){
            if(i+1<H){
                dp[i+1][j] = max(dp[i+1][j],dp[i][j]+a[i+1][j]);
            }
            if(j+1<W){
                dp[i][j+1] = max(dp[i][j+1],dp[i][j]+a[i][j+1]);
            }
        }
    }
    cout << dp[H-1][W-1] << endl;
}
