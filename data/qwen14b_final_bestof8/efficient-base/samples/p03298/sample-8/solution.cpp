#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

ull dp[19][19][1 << 18];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string S;
    cin >> S;

    dp[0][0][0] = 1;
    for(int i = 0; i < 2 * N; ++i){
        int idx = i / N;
        int bit = i % N;
        for(int j = 0; j <= N; ++j){
            for(int k = 0; k <= N; ++k){
                if(dp[idx][j][k] == 0) continue;
                if(i < N){
                    dp[idx + 1][j + 1][k | (1 << bit)] += dp[idx][j][k];
                    dp[idx + 1][j][k] += dp[idx][j][k];
                } else {
                    dp[idx + 1][j][k | (1 << bit)] += dp[idx][j][k];
                    if(S[N - 1 - idx] == S[i]) dp[idx + 1][j][k] += dp[idx][j][k];
                }
            }
        }
    }

    ull ans = 0;
    for(int i = 0; i <= N; ++i){
        ans += dp[N][i][(1 << N) - 1];
    }
    cout << ans << '\n';

    return 0;
}
