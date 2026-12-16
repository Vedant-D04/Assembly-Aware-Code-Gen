#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    string s, t;
    cin >> s >> t;
    
    const int n = s.size();
    vector<vector<int>> d(n, vector<int>(26, -1));
    for (int i = n - 1; i >= 0; --i) {
        for (int j = 0; j < 26; ++j)
            d[i][j] = d[i+1][j];
        d[i][s[i]-'a'] = i;
    }
    
    int64_t ans = 0;
    int pos = 0;
    for (char c : t) {
        if (d[pos][c-'a'] == -1) {
            cout << -1 << '\n';
            return 0;
        }
        pos = d[pos][c-'a'] + 1;
        if (pos >= n) pos -= n, ans += n;
    }
    
    cout << ans + pos << '\n';
    return 0;
}
