#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int h,w;
    cin>>h>>w;
    vector<vector<int>> cost(10,vector<int>(10));
    for(int i=0;i<10;++i){
        for(int j=0;j<10;++j){
            cin>>cost[i][j];
        }
    }
    vector<vector<int>> grid(h,vector<int>(w));
    for(int i=0;i<h;++i){
        for(int j=0;j<w;++j){
            cin>>grid[i][j];
        }
    }
    const int INF = 1e9;
    vector<vector<int>> dp(h*w+1,vector<int>(10,INF));
    dp[0][1] = 0;
    for(int k=0;k<h*w;++k){
        int x = k / w;
        int y = k % w;
        if(grid[x][y] == -1) continue;
        int src = grid[x][y];
        for(int dst=0;dst<=9;++dst){
            if(dp[k][src] == INF) continue;
            dp[k+1][dst] = min(dp[k+1][dst],dp[k][src] + cost[src][dst]);
        }
    }
    int ans = INF;
    for(int dst=0;dst<=9;++dst){
        ans = min(ans,dp[h*w][dst]);
    }
    cout<<ans;
}
