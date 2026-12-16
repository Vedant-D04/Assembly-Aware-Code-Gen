#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    string s, t;
    cin >> s >> t;

    // Check if all characters in t are present in s
    set<char> q(s.begin(), s.end());
    for (auto x : t) {
        if (!q.count(x)) {
            cout << -1 << '\n';
            return 0;
        }
    }

    const int n = s.size();
    s += s; // Concatenate s with itself
    vector<vector<int>> d(n, vector<int>(26, -1));
    
    // Build the lookup table
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 26; ++j) {
            d[i][j] = d[max(0, i - 1)][j];
        }
        d[i][s[i] - 'a'] = i;
    }

    int64_t ans = 0;
    int pos = 0;
    for (char c : t) {
        int idx = c - 'a';
        pos = d[pos][idx] + 1;
        if (pos >= n) {
            pos -= n;
            ans += n;
        }
    }
    cout << ans + pos << '\n';

    return 0;
}
