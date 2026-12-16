#include <bits/stdc++.h>
using namespace std;

int main(){
    int h, w;
    cin >> h >> w;
    vector<vector<int>> c(10, vector<int>(10));
    for(int i = 0; i < 10; ++i){
        for(int j = 0; j < 10; ++j){
            cin >> c[i][j];
        }
    }
    vector<vector<int>> a(h, vector<int>(w));
    for(int i = 0; i < h; ++i){
        for(int j = 0; j < w; ++j){
            cin >> a[i][j];
        }
    }

    const int INF = 1e9 + 7;
    vector<vector<int>> dp(10, vector<int>(1 << 10, INF));
    dp[0][0] = 0;

    for(int i = 0; i < 10; ++i){
        for(int mask = 0; mask < (1 << 10); ++mask){
            if(dp[i][mask] == INF) continue;
            for(int j = 0; j < 10; ++j){
                if(mask & (1 << j)) continue;
                int next_mask = mask | (1 << j);
                dp[j][next_mask] = min(dp[j][next_mask], dp[i][mask] + c[i][j]);
            }
        }
    }

    int ans = INF;
    for(int mask = 0; mask < (1 << 10); ++mask){
        bool valid = true;
        for(int i = 0; i < h; ++i){
            for(int j = 0; j < w; ++j){
                if(a[i][j] != -1 && !(mask & (1 << a[i][j]))){
                    valid = false;
                    break;
                }
            }
            if(!valid) break;
        }
        if(valid){
            ans = min(ans, dp[1][mask]);
        }
    }

    cout << ans << endl;
    return 0;
}
