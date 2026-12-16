#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

void add(int& a, const int& b) {
    a = (a + b) % MOD;
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // dp[j][l]: number of ways to get xor j with l elements
    vector<vector<int>> dp(256, vector<int>(n + 1, 0));
    dp[0][0] = 1;

    for (int i = 0; i < n; ++i) {
        int x = a[i];
        for (int j = 255; j >= 0; --j) {
            for (int l = i; l >= 0; --l) {
                add(dp[j ^ x][l + 1], dp[j][l]);
            }
        }
    }

    int ans = 0;
    int fact = 1;
    for (int i = 1; i <= n; ++i) {
        fact = (fact * i) % MOD;
        add(ans, (long long)dp[k][i] * fact % MOD);
    }

    cout << ans << '\n';
    return 0;
}
