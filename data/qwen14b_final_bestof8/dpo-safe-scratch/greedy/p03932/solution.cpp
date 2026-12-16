#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int h,w;
    cin >> h >> w;
    vector<vector<int>> a(h,vector<int>(w));
    for(int i=0;i<h;i++){
        for(int j=0;j<w;j++){
            cin >> a[i][j];
        }
    }
    vector<vector<int>> dp(h,vector<int>(w,0));
    dp[0][0] = a[0][0];
    for(int i=0;i<h;i++){
        for(int j=0;j<w;j++){
            if(i+1<h){
                dp[i+1][j] = max(dp[i+1][j],dp[i][j]+a[i+1][j]);
            }
            if(j+1<w){
                dp[i][j+1] = max(dp[i][j+1],dp[i][j]+a[i][j+1]);
            }
        }
    }
    cout << dp[h-1][w-1] << "\n";
}
