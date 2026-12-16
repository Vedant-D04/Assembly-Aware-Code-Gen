#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, T;
    cin >> N >> T;

    vector<int> D(N);
    for (int i = 0; i < N; ++i) {
        cin >> D[i];
    }

    // Sort the difficulties to handle them in increasing order
    sort(D.begin(), D.end());

    // dp[i][j] will store the number of ways to reach stage i with j consecutive easier stages
    vector<vector<long long>> dp(N + 1, vector<long long>(T + 1, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j <= T; ++j) {
            dp[i][j] = dp[i - 1][0];
            if (j > 0) {
                dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % MOD;
            }
        }
        for (int j = 1; j <= T; ++j) {
            dp[i][j] = (dp[i][j] + dp[i][j - 1]) % MOD;
        }
    }

    long long result = 0;
    for (int j = 0; j <= T; ++j) {
        result = (result + dp[N][j]) % MOD;
    }

    cout << result << endl;

    return 0;
}
