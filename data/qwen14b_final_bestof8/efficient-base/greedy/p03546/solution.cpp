#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    cin >> H >> W;

    vector<vector<int>> cost(10, vector<int>(10));
    for(int i = 0; i < 10; ++i){
        for(int j = 0; j < 10; ++j){
            cin >> cost[i][j];
        }
    }

    vector<vector<int>> grid(H, vector<int>(W));
    for(int i = 0; i < H; ++i){
        for(int j = 0; j < W; ++j){
            cin >> grid[i][j];
        }
    }

    const int INF = 1e9;
    vector<vector<int>> dp(10, vector<int>(10, INF));
    dp[0][0] = 0;

    for(int k = 0; k < 10; ++k){
        vector<vector<int>> next_dp(10, vector<int>(10, INF));
        for(int i = 0; i < 10; ++i){
            for(int j = 0; j < 10; ++j){
                if(dp[i][j] == INF) continue;
                for(int x = 0; x < 10; ++x){
                    for(int y = 0; y < 10; ++y){
                        next_dp[x][y] = min(next_dp[x][y], dp[i][j] + cost[i][x] + cost[j][y]);
                    }
                }
            }
        }
        dp = move(next_dp);
    }

    int result = INF;
    for(int i = 0; i < 10; ++i){
        for(int j = 0; j < 10; ++j){
            result = min(result, dp[i][j]);
        }
    }

    for(int i = 0; i < H; ++i){
        for(int j = 0; j < W; ++j){
            if(grid[i][j] != -1){
                result += dp[grid[i][j]][1];
            }
        }
    }

    cout << result << '\n';
}
