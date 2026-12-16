#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll dp[1 << 18][18][18];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    int len = 2 * N;
    
    // Initialize dp array
    memset(dp, 0, sizeof(dp));
    dp[0][0][0] = 1;

    for(int mask = 0; mask < (1 << len); ++mask){
        int redCount = __builtin_popcount(mask);
        int blueCount = len - redCount;
        
        if(redCount <= N && blueCount <= N){
            for(int r = 0; r <= min(N, redCount); ++r){
                for(int b = 0; b <= min(N, blueCount); ++b){
                    if(dp[mask][r][b] == 0) continue;
                    
                    for(int i = 0; i < len; ++i){
                        if(mask & (1 << i)) continue; // Skip already used positions
                        
                        // Try placing a character in position i
                        int newMask = mask | (1 << i);
                        int newRedCount = redCount + 1;
                        int newBlueCount = blueCount;
                        
                        if(S[i] == S[len - i - 1]){
                            if(newRedCount <= N && newBlueCount <= N){
                                dp[newMask][newRedCount][b] += dp[mask][r][b];
                            }
                        } else {
                            newRedCount = redCount;
                            newBlueCount = blueCount + 1;
                            if(newRedCount <= N && newBlueCount <= N){
                                dp[newMask][r][newBlueCount] += dp[mask][r][b];
                            }
                        }
                    }
                }
            }
        }
    }

    ll result = 0;
    for(int r = 0; r <= N; ++r){
        for(int b = 0; b <= N; ++b){
            result += dp[(1 << len) - 1][r][b];
        }
    }

    cout << result << "\n";
    return 0;
}
