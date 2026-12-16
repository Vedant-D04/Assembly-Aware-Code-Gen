#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int MOD = 1000000007;

int main() {
    int N;
    string S;
    cin >> N >> S;

    // dp[i][j][k] will store the number of ways to color the first i characters
    // such that the red characters form a prefix of the first j characters of the reversed blue string
    // and the blue characters form a suffix of the first k characters of the reversed red string.
    vector<vector<vector<int>>> dp(N + 1, vector<vector<int>>(N + 1, vector<int>(N + 1, 0)));

    // Base case: There's one way to color an empty prefix and suffix (do nothing).
    dp[0][0][0] = 1;

    for (int i = 0; i < 2 * N; ++i) {
        for (int j = 0; j <= N; ++j) {
            for (int k = 0; k <= N; ++k) {
                // If we color the i-th character red, it must match the (2N - 1 - i)-th character of the reversed blue string.
                if (i < N && j > 0 && S[i] == S[2 * N - 1 - i]) {
                    dp[i + 1][j][k] = (dp[i + 1][j][k] + dp[i][j - 1][k]) % MOD;
                }
                // If we color the i-th character blue, it must match the (2N - 1 - i)-th character of the reversed red string.
                if (i >= N && k > 0 && S[i] == S[2 * N - 1 - i]) {
                    dp[i + 1][j][k] = (dp[i + 1][j][k] + dp[i][j][k - 1]) % MOD;
                }
                // If we don't color the i-th character at all, it doesn't affect the counts.
                dp[i + 1][j][k] = (dp[i + 1][j][k] + dp[i][j][k]) % MOD;
            }
        }
    }

    // The result is the number of ways to color the entire string such that the red and blue parts match the condition.
    cout << dp[2 * N][N][N] << endl;

    return 0;
}
