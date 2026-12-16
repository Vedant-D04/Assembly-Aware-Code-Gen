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
    s += s; // Concatenate s with itself
    vector<vector<int>> d(26, vector<int>(n, -1));

    // Precompute the positions of each character in s
    for (int i = n - 1; i >= 0; --i) {
        for (int j = 0; j < 26; ++j) {
            d[j][i] = (s[i] - 'a' == j) ? i : d[j][i + 1];
        }
    }

    int64_t ans = 0;
    int pos = 0;
    for (char c : t) {
        pos = d[c - 'a'][pos] + 1;
        if (pos >= n) {
            pos -= n;
            ans += n;
        }
        if (pos == -1) {
            cout << -1 << '\n';
            return 0;
        }
    }
    cout << ans + pos << '\n';

    return 0;
}
