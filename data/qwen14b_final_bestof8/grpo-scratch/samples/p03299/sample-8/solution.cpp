#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    vector<int> h(N);
    for (int &x : h) cin >> x;

    vector<vector<long long>> dp(N, vector<long long>(101, 0));
    dp[0][h[0]] = 1;

    for (int i = 1; i < N; ++i) {
        for (int j = 1; j <= h[i]; ++j) {
            dp[i][j] = dp[i - 1][j];
            if (j > 1) {
                dp[i][j] = (dp[i][j] + 2 * dp[i - 1][j - 1]) % MOD;
            }
        }
    }

    long long result = 0;
    for (int j = 1; j <= h.back(); ++j) {
        result = (result + dp[N - 1][j]) % MOD;
    }

    cout << result << endl;
    return 0;
}
