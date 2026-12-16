#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    string s, t;
    cin >> s >> t;

    // Check if all characters in t are in s
    set<char> q(s.begin(), s.end());
    for (auto x : t) {
        if (!q.count(x)) {
            cout << -1 << '\n';
            return 0;
        }
    }

    const int n = s.size();
    s += s;
    vector<int> d(n * 26, -1);

    // Precompute positions of each character in s
    for (int i = 0; i < n * 2; ++i) {
        d[i * 26 + (s[i] - 'a')] = i;
    }

    int64_t ans = 0;
    int pos = 0;
    for (char c : t) {
        int idx = c - 'a';
        pos = d[pos * 26 + idx] + 1;
        if (pos >= n) pos -= n, ans += n;
    }

    cout << ans + pos << '\n';
    return 0;
}
