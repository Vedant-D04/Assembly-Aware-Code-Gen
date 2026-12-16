#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 998244353;

int main() {
    string S;
    long long K;
    cin >> S >> K;

    int n = S.size();
    vector<int> zeros(n + 1), ones(n + 1);

    for (int i = 0; i < n; ++i) {
        zeros[i + 1] = zeros[i] + (S[i] == '0');
        ones[i + 1] = ones[i] + (S[i] == '1');
    }

    if (K >= n * (n - 1) / 2) {
        K = n * (n - 1) / 2;
    }

    vector<vector<int>> dp(n + 1, vector<int>(K + 1));
    dp[0][0] = 1;

    for (int i = 0; i < n; ++i) {
        for (int k = 0; k <= K; ++k) {
            dp[i + 1][k] = dp[i][k];
            if (k > 0 && zeros[i + 1] > 0 && ones[i + 1] > 0) {
                dp[i + 1][k] = (dp[i + 1][k] + dp[i][k - 1]) % MOD;
            }
        }
    }

    int result = 0;
    for (int i = 0; i <= n; ++i) {
        result = (result + dp[n][i]) % MOD;
    }

    cout << result << endl;

    return 0;
}
