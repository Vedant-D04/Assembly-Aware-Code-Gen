#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    vector<int> h(N);
    for (int i = 0; i < N; ++i) {
        cin >> h[i];
    }

    // dp[i][j][k] means the number of ways to paint the first i columns
    // such that the last column has j red squares and the second last column has k red squares
    vector<vector<vector<long long>>> dp(N + 1, vector<vector<long long>>(3, vector<long long>(3, 0)));
    dp[0][0][0] = 1;

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= 2; ++j) {
            for (int k = 0; k <= 2; ++k) {
                if (dp[i][j][k] == 0) continue;
                for (int l = 0; l <= 2; ++l) {
                    if (j + k + l <= min(h[i], h[i + 1]) - 1) {
                        dp[i + 1][l][j] = (dp[i + 1][l][j] + dp[i][j][k]) % MOD;
                    }
                }
            }
        }
    }

    long long result = 0;
    for (int j = 0; j <= 2; ++j) {
        for (int k = 0; k <= 2; ++k) {
            result = (result + dp[N][j][k]) % MOD;
        }
    }

    cout << result << endl;
    return 0;
}
