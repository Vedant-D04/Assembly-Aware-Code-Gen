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
    
    vector<vector<int>> A(H, vector<int>(W));
    for(int i = 0; i < H; ++i){
        for(int j = 0; j < W; ++j){
            cin >> A[i][j];
        }
    }
    
    const int INF = 1e9;
    vector<vector<int>> dp(10, vector<int>(10, INF));
    for(int i = 0; i < 10; ++i){
        dp[i][1] = cost[i][1];
    }
    
    for(int k = 2; k <= 9; ++k){
        vector<vector<int>> next_dp(10, vector<int>(10, INF));
        for(int i = 0; i < 10; ++i){
            for(int j = 0; j < 10; ++j){
                for(int m = 0; m < 10; ++m){
                    if(dp[m][k-1] != INF){
                        next_dp[i][k] = min(next_dp[i][k], dp[m][k-1] + cost[m][i]);
                    }
                }
            }
        }
        swap(dp, next_dp);
    }
    
    int result = 0;
    for(int i = 0; i < H; ++i){
        for(int j = 0; j < W; ++j){
            if(A[i][j] != -1){
                result += dp[A[i][j]][1];
            }
        }
    }
    
    cout << result << '\n';
    return 0;
}
