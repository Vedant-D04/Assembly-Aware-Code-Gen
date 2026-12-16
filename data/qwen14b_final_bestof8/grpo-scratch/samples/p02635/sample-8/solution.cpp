#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

// Function to calculate (a * b) % MOD
long long mul(long long a, long long b) {
    return (a * b) % MOD;
}

// Function to calculate (a + b) % MOD
long long add(long long a, long long b) {
    return (a + b) % MOD;
}

int main() {
    string S;
    long long K;
    cin >> S >> K;

    int n = S.size();
    int n0 = 0, n1 = 0;
    for (char c : S) {
        if (c == '0') n0++;
        else n1++;
    }

    // If there are no '1's or no '0's, the number of possible strings is 1
    if (n0 == 0 || n1 == 0) {
        cout << 1 << endl;
        return 0;
    }

    // DP table where dp[i][j] represents the number of ways to arrange i '0's and j '1's
    vector<vector<long long>> dp(n0 + 1, vector<long long>(n1 + 1, 0));
    dp[0][0] = 1;

    for (int k = 0; k <= K; ++k) {
        for (int i = 0; i <= n0; ++i) {
            for (int j = 0; j <= n1; ++j) {
                if (dp[i][j] == 0) continue;
                if (i > 0) dp[i - 1][j] = add(dp[i - 1][j], dp[i][j]);
                if (j > 0) dp[i][j - 1] = add(dp[i][j - 1], dp[i][j]);
            }
        }
    }

    long long result = 0;
    for (int i = 0; i <= n0; ++i) {
        for (int j = 0; j <= n1; ++j) {
            result = add(result, dp[i][j]);
        }
    }

    cout << result << endl;

    return 0;
}
