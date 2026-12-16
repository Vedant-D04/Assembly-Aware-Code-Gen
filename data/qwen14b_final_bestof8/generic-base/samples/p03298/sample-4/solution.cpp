#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

typedef unsigned long long ull;

ull dp[18][18][2];

ull solve(const string& s, int n, int i, int j, bool is_red) {
    if (i > j) return 1;
    if (dp[i][j][is_red] != -1) return dp[i][j][is_red];
    
    ull ans = 0;
    if (s[i] == s[j]) {
        ans += solve(s, n, i + 1, j - 1, is_red);
        if (is_red) ans += solve(s, n, i + 1, j, false);
        else ans += solve(s, n, i, j - 1, true);
    }
    if (!is_red) ans += solve(s, n, i + 1, j, is_red);
    if (is_red) ans += solve(s, n, i, j - 1, is_red);
    
    return dp[i][j][is_red] = ans;
}

int main() {
    int n;
    cin >> n;
    string s;
    cin >> s;
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            dp[i][j][0] = dp[i][j][1] = -1;
        }
    }
    
    cout << solve(s, n, 0, 2 * n - 1, true) << endl;
    
    return 0;
}
