#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    vector<int> h(N);
    for (int i = 0; i < N; ++i) {
        cin >> h[i];
    }

    // dp[i][j] will store the number of ways to paint the first i columns
    // such that the i-th column has j remaining squares.
    vector<vector<int>> dp(N + 1, vector<int>(1001, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j <= h[i - 1]; ++j) {
            if (j > 0) {
                dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % MOD;
            }
            if (i > 1 && j > 0 && h[i - 2] >= j) {
                dp[i][j] = (dp[i][j] + dp[i - 1][j] * 6) % MOD;
            }
        }
    }

    int result = 0;
    for (int j = 0; j <= h[N - 1]; ++j) {
        result = (result + dp[N][j]) % MOD;
    }

    cout << result << endl;
    return 0;
}
