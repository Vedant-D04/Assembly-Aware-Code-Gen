#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;
const long long INF = 1e18;

long long dp[100001][100001];

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, a, b;
    cin >> n >> a >> b;

    vector<long long> s(n);
    for (int i = 0; i < n; ++i) {
        cin >> s[i];
    }

    sort(s.begin(), s.end());

    // Initialize DP table
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= n; ++j) {
            dp[i][j] = 0;
        }
    }

    // Base case: There's one way to divide an empty set
    dp[0][0] = 1;

    // Fill DP table
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j <= n; ++j) {
            if (s[i-1] - s[j-1] >= a && s[i-1] - s[j-1] < b) {
                dp[i][j] = (dp[i-1][j] + dp[i-1][j-1]) % MOD;
            } else if (s[i-1] - s[j-1] >= b) {
                dp[i][j] = (dp[i-1][j] + dp[i-1][j-1]) % MOD;
            }
        }
    }

    cout << dp[n][n] << endl;

    return 0;
}
