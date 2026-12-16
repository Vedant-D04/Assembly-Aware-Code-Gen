#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

int main() {
    int N, T;
    cin >> N >> T;
    vector<int> D(N);
    for (int i = 0; i < N; ++i) {
        cin >> D[i];
    }

    // Sort the difficulties
    sort(D.begin(), D.end());

    // dp[i][j] will store the number of ways to arrange the first i stages
    // such that the i-th stage is the j-th smallest among them.
    vector<vector<int>> dp(N + 1, vector<int>(N + 1, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= N; ++j) {
            dp[i][j] = dp[i - 1][j];
            if (j > T && D[i - 1] >= D[i - j - 1]) {
                dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % MOD;
            }
        }
    }

    int result = 0;
    for (int j = 1; j <= N; ++j) {
        result = (result + dp[N][j]) % MOD;
    }

    cout << result << endl;

    return 0;
}
