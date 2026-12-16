#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll dp[19][19][1 << 18];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    memset(dp, 0, sizeof(dp));
    dp[0][0][0] = 1;

    for(int i = 0; i < 2 * N; ++i){
        int half = i / 2;
        for(int j = 0; j <= half; ++j){
            for(int k = 0; k < (1 << half); ++k){
                if(dp[half][j][k] == 0) continue;
                if(i < N){
                    // Red
                    dp[half + 1][j][k | (1 << j)] += dp[half][j][k];
                    // Blue
                    dp[half][j + 1][k] += dp[half][j][k];
                } else {
                    // Red
                    if(S[i] == S[2 * N - 1 - i]){
                        dp[half + 1][j][k | (1 << j)] += dp[half][j][k];
                    }
                    // Blue
                    if(S[i] == S[2 * N - 1 - i]){
                        dp[half][j + 1][k] += dp[half][j][k];
                    }
                }
            }
        }
    }

    ll ans = 0;
    for(int j = 0; j <= N; ++j){
        for(int k = 0; k < (1 << N); ++k){
            ans += dp[N][j][k];
        }
    }

    cout << ans << '\n';

    return 0;
}
