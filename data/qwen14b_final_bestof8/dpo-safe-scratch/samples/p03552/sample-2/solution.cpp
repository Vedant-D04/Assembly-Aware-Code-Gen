#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, Z, W;
    cin >> N >> Z >> W;

    vector<int> A(N);
    for(auto &a: A) cin >> a;

    vector<vector<int>> dp(N+1, vector<int>(N+1, -INF));

    // Base case
    dp[0][0] = 0;

    for(int i = 0; i < N; ++i){
        for(int j = 0; j <= i; ++j){
            if(dp[i][j] == -INF) continue;

            // X's turn
            for(int k = 1; k + i <= N; ++k){
                dp[i+k][j] = max(dp[i+k][j], abs(A[i+k-1] - W) + dp[i][j]);
            }

            // Y's turn
            for(int k = 1; k + j <= N; ++k){
                dp[i][j+k] = min(dp[i][j+k], -abs(A[j+k-1] - Z) + dp[i][j]);
            }
        }
    }

    cout << (dp[N][N] + abs(W - Z)) / 2 << "\n";

    return 0;
}
