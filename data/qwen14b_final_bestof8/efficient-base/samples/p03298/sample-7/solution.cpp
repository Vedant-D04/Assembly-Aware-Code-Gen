#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

constexpr int MAX_N = 18;
constexpr ull MOD = 1000000007;

ull dp[1 << MAX_N][MAX_N + 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string S;
    cin >> S;

    // Initialize dp array
    for (int i = 0; i < (1 << N); ++i) {
        for (int j = 0; j <= N; ++j) {
            dp[i][j] = 0;
        }
    }

    // Base case
    dp[0][0] = 1;

    // Fill the dp table
    for (int mask = 0; mask < (1 << N); ++mask) {
        for (int j = 0; j <= N; ++j) {
            if (dp[mask][j] == 0) continue;
            for (int k = 0; k < N; ++k) {
                if ((mask & (1 << k)) == 0 && S[k] == S[N + k]) {
                    dp[mask | (1 << k)][j + 1] = (dp[mask | (1 << k)][j + 1] + dp[mask][j]) % MOD;
                }
            }
        }
    }

    // Sum up all valid configurations
    ull result = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        result = (result + dp[mask][N]) % MOD;
    }

    cout << result << '\n';

    return 0;
}
