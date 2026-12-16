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
    vector<vector<int>> d(n * 2, vector<int>(26, -1));
    for (int i = 0; i < 26; ++i) {
        for (int j = 2 * n - 1; j >= 0; --j) {
            if (s[j] == 'a' + i) {
                d[j][i] = j;
            } else if (j < 2 * n - 1) {
                d[j][i] = d[j + 1][i];
            }
        }
    }

    int64_t ans = 0;
    int pos = 0;
    for (char c : t) {
        int idx = c - 'a';
        pos = d[pos][idx];
        if (pos == -1) {
            cout << -1 << '\n';
            return 0;
        }
        pos = (pos + 1) % n;
        if (pos == 0) {
            ans += n;
        }
    }

    cout << ans + pos << '\n';

    return 0;
}
