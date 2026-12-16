#include <iostream>
#include <string>
#include <vector>

using namespace std;

typedef long long ll;

ll dp[19][19][2][2];

ll solve(int n, int i, int j, int p1, int p2, const string &s) {
    if (i > j) {
        return 1;
    }
    if (dp[i][j][p1][p2] != -1) {
        return dp[i][j][p1][p2];
    }
    ll ans = 0;
    if (s[i] == s[j]) {
        ans += solve(n, i + 1, j - 1, p1, p2, s);
        if (p1 == 0) {
            ans += solve(n, i + 1, j - 1, 1, p2, s);
        }
        if (p2 == 0) {
            ans += solve(n, i + 1, j - 1, p1, 1, s);
        }
        if (p1 == 0 && p2 == 0) {
            ans += solve(n, i + 1, j - 1, 1, 1, s);
        }
    } else {
        if (p1 == 0 && p2 == 0) {
            ans += solve(n, i + 1, j - 1, 1, 1, s);
        }
    }
    return dp[i][j][p1][p2] = ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    string s;
    cin >> n >> s;
    
    memset(dp, -1, sizeof(dp));
    cout << solve(n, 0, 2 * n - 1, 0, 0, s) << '\n';
    
    return 0;
}
