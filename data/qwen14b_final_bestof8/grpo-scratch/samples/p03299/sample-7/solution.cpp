#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    vector<int> h(N);
    for (int i = 0; i < N; ++i) {
        cin >> h[i];
    }

    vector<vector<long long>> dp(N, vector<long long>(101, 0));
    dp[0][0] = 1;
    dp[0][1] = 1;

    for (int i = 1; i < N; ++i) {
        int max_h = min(h[i], h[i - 1]) - 1;
        for (int j = 0; j <= max_h; ++j) {
            dp[i][j] = (dp[i][j] + dp[i - 1][j]) % MOD;
            if (j > 0) {
                dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % MOD;
            }
        }
    }

    long long result = 0;
    for (int j = 0; j <= min(h[N - 1], h[N - 2]) - 1; ++j) {
        result = (result + dp[N - 1][j]) % MOD;
    }

    cout << result << endl;
    return 0;
}
