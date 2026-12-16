#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int H, W;
    cin >> H >> W;
    
    vector<vector<int>> c(10, vector<int>(10));
    for(int i = 0; i < 10; ++i){
        for(int j = 0; j < 10; ++j){
            cin >> c[i][j];
        }
    }
    
    vector<vector<int>> A(H, vector<int>(W));
    for(int i = 0; i < H; ++i){
        for(int j = 0; j < W; ++j){
            cin >> A[i][j];
        }
    }
    
    const ll INF = 1e18;
    vector<ll> dp(10, INF);
    dp[1] = 0;
    
    for(int i = 0; i < H; ++i){
        for(int j = 0; j < W; ++j){
            if(A[i][j] == -1) continue;
            vector<ll> new_dp(10, INF);
            for(int k = 0; k < 10; ++k){
                if(dp[k] != INF){
                    new_dp[1] = min(new_dp[1], dp[k] + c[k][A[i][j]]);
                }
            }
            dp = move(new_dp);
        }
    }
    
    cout << dp[1] << '\n';
    
    return 0;
}
