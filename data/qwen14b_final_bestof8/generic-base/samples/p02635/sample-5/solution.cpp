#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
    string s;
    long long k;
    cin >> s >> k;
    int n = s.size();
    int zero_count = 0;
    for (char c : s) if (c == '0') zero_count++;

    vector<vector<int>> dp(n + 1, vector<int>(zero_count + 1, 0));
    dp[0][0] = 1;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= zero_count; ++j) {
            dp[i + 1][j] = (dp[i + 1][j] + dp[i][j]) % MOD;
            if (s[i] == '0' && j > 0) {
                dp[i + 1][j - 1] = (dp[i + 1][j - 1] + dp[i][j]) % MOD;
            }
        }
    }

    long long result = 0;
    for (int i = 0; i <= zero_count; ++i) {
        long long comb = 1;
        for (int j = 0; j < i; ++j) {
            comb = comb * (n - j) % MOD;
            comb = comb * modInverse(j + 1, MOD) % MOD;
        }
        result = (result + dp[n][i] * comb) % MOD;
    }

    cout << result << endl;
    return 0;
}

long long modInverse(long long a, long long m) {
    long long m0 = m, t, q;
    long long x0 = 0, x1 = 1;
    if (m == 1) return 0;
    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m, a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }
    if (x1 < 0) x1 += m0;
    return x1;
}
