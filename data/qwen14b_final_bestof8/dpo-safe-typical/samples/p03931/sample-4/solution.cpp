#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1000000007;

void add(int& a, int b) {
    a = (a + b) % MOD;
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (auto& x : a) cin >> x;

    // Initialize DP table
    vector<vector<int>> dp(256, vector<int>(n + 1));
    dp[0][0] = 1;

    // Fill DP table
    for (int x : a) {
        for (int j = 255; j >= 0; --j) {
            for (int k = n; k > 0; --k) {
                add(dp[j ^ x][k], dp[j][k - 1]);
            }
        }
    }

    // Calculate the result
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        int fact = 1;
        for (int j = 1; j <= i; ++j) {
            fact = 1LL * fact * j % MOD;
        }
        add(ans, 1LL * dp[k][i] * fact % MOD);
    }

    cout << ans << '\n';
    return 0;
}
