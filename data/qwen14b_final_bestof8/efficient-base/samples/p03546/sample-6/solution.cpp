#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    cin >> H >> W;

    int c[10][10];
    for(int i = 0; i < 10; ++i){
        for(int j = 0; j < 10; ++j){
            cin >> c[i][j];
        }
    }

    int A[H][W];
    for(int i = 0; i < H; ++i){
        for(int j = 0; j < W; ++j){
            cin >> A[i][j];
        }
    }

    const int INF = 1e9;
    vector<vector<int>> dp(1 << 10, vector<int>(H * W + 1, INF));
    dp[1][0] = 0;

    for(int mask = 1; mask < (1 << 10); ++mask){
        for(int k = 0; k < H * W; ++k){
            if(dp[mask][k] == INF) continue;
            int r = k / W;
            int c = k % W;
            if(A[r][c] != -1){
                int bit = 1 << A[r][c];
                if(mask & bit) continue;
                for(int d = 0; d < 10; ++d){
                    if(d == A[r][c]) continue;
                    int new_mask = mask | (1 << d);
                    dp[new_mask][k + 1] = min(dp[new_mask][k + 1], dp[mask][k] + c[A[r][c]][d]);
                }
            }else{
                dp[mask][k + 1] = min(dp[mask][k + 1], dp[mask][k]);
            }
        }
    }

    int result = INF;
    for(int mask = 0; mask < (1 << 10); ++mask){
        if(mask == ((1 << 10) - 1)){
            result = min(result, dp[mask][H * W]);
        }
    }

    cout << result << '\n';

    return 0;
}
