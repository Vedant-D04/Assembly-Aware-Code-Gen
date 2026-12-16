#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 100;

int main() {
    int N;
    cin >> N;
    vector<int> h(N);
    for (int i = 0; i < N; ++i) {
        cin >> h[i];
    }

    // dp[i][j]: number of ways to paint the first i columns
    // such that the last column has j squares painted red at the bottom
    vector<vector<long long>> dp(N, vector<long long>(4, 0));

    // Base case: for the first column, we can have 0, 1, 2, or 3 red squares
    dp[0][0] = 1;
    dp[0][1] = 1;
    dp[0][2] = 1;
    dp[0][3] = 1;

    for (int i = 1; i < N; ++i) {
        vector<long long> new_dp(4, 0);
        for (int j = 0; j <= min(h[i], h[i-1]) - 1; ++j) {
            for (int k = 0; k <= min(h[i], h[i-1]) - 1; ++k) {
                if (j == k) {
                    new_dp[0] = (new_dp[0] + dp[i-1][j]) % MOD;
                } else if (j + k == 1) {
                    new_dp[1] = (new_dp[1] + dp[i-1][j]) % MOD;
                } else if (j + k == 2) {
                    new_dp[2] = (new_dp[2] + dp[i-1][j]) % MOD;
                } else if (j + k == 3) {
                    new_dp[3] = (new_dp[3] + dp[i-1][j]) % MOD;
                }
            }
        }
        dp[i] = new_dp;
    }

    long long result = 0;
    for (int j = 0; j <= min(h[N-1], h[N-2]) - 1; ++j) {
        result = (result + dp[N-1][j]) % MOD;
    }

    cout << result << endl;
    return 0;
}
