#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long N, A, B;
    cin >> N >> A >> B;

    vector<long long> S(N);
    for (auto &s : S) cin >> s;

    long long dp[2][N + 1] = {0};
    dp[0][0] = 1;

    for (int i = 0; i < N; ++i) {
        for (int j = N; j >= 0; --j) {
            if (j > 0 && S[i] - S[j - 1] >= A) {
                dp[1][j] = (dp[1][j] + dp[0][j - 1]) % MOD;
            }
            if (j > 0 && S[i] - S[j - 1] >= B) {
                dp[0][j] = (dp[0][j] + dp[1][j - 1]) % MOD;
            }
            dp[0][j] = (dp[0][j] + dp[0][j]) % MOD;
            dp[1][j] = (dp[1][j] + dp[1][j]) % MOD;
        }
        swap(dp[0], dp[1]);
        fill(dp[1], dp[1] + N + 1, 0);
    }

    long long result = 0;
    for (int i = 0; i <= N; ++i) {
        result = (result + dp[0][i]) % MOD;
    }

    cout << result << endl;

    return 0;
}
