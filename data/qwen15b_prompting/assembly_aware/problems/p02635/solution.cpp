#include <iostream>
#include <vector>

using namespace std;

const int MOD = 998244353;
const int MAX_N = 300;

int dp[MAX_N][MAX_N];

void preprocess() {
    for (int i = 0; i <= MAX_N; ++i) {
        for (int j = 0; j <= MAX_N; ++j) {
            if (i == 0 || j == 0) {
                dp[i][j] = 0;
            } else if (i == j) {
                dp[i][j] = 1;
            } else {
                dp[i][j] = dp[i-1][j] + dp[i][j-1];
                dp[i][j] %= MOD;
            }
        }
    }
}

int main() {
    preprocess();

    string s;
    int k;
    cin >> s >> k;

    int n = s.length();
    vector<int> dp(n+1);
    dp[0] = 1;

    for (int i = 0; i < k; ++i) {
        vector<int> new_dp(n+1);
        for (int j = 0; j <= n; ++j) {
            for (int l = 0; l < j; ++l) {
                if (s[l] == '0' && s[j] == '1') {
                    new_dp[j+1] += dp[l] * dp[j-l-1];
                    new_dp[j+1] %= MOD;
                }
            }
        }
        swap(dp, new_dp);
    }

    cout << dp[n] << endl;

    return 0;
}
