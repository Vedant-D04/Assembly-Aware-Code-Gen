#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    string s, t;
    cin >> s >> t;

    // Check if all characters of t are in s
    set<char> q(s.begin(), s.end());
    for (auto x : t) {
        if (!q.count(x)) {
            cout << -1 << '\n';
            return 0;
        }
    }

    const int n = s.size();
    s += s;
    vector<vector<int>> d(n, vector<int>(26, n));

    for (int i = n - 1; i >= 0; --i) {
        d[i] = d[i + 1];
        d[i][s[i] - 'a'] = i;
    }

    int64_t ans = 0;
    int pos = 0;
    for (char c : t) {
        pos = d[pos][c - 'a'] + 1;
        if (pos >= n) pos -= n, ++ans;
    }

    cout << ans * n + pos << '\n';

    return 0;
}
