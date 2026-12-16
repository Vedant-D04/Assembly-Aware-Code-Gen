#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

typedef long long ll;

const int MAXN = 19;
const ll MOD = 1e9 + 7;

ll dp[MAXN][MAXN][2];
vector<pair<int, int>> matches[MAXN];

void preprocess(const string &s, int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = n; j < 2 * n; ++j) {
            if (s[i] == s[j]) {
                matches[i].emplace_back(j - n, i);
            }
        }
    }
}

void solve(int n) {
    fill(dp[0][0], dp[n][n] + 2, 0);
    dp[0][0][0] = 1;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= i; ++j) {
            for (auto &[bluePos, redPos] : matches[i]) {
                if (j > bluePos) continue;
                dp[i + 1][j + 1][0] = (dp[i + 1][j + 1][0] + dp[i][j][0]) % MOD;
                dp[i + 1][j][1] = (dp[i + 1][j][1] + dp[i][j][0]) % MOD;
                if (j > bluePos && bluePos >= 0) {
                    dp[i + 1][j][1] = (dp[i + 1][j][1] + dp[i][j - 1][1]) % MOD;
                }
            }
        }
    }

    ll result = (dp[n][n][0] + dp[n][n][1]) % MOD;
    cout << result << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    string s;
    cin >> n >> s;

    preprocess(s, n);
    solve(n);

    return 0;
}
