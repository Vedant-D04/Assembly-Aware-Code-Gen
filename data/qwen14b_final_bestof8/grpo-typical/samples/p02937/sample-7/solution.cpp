#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;

    // Check if all characters in t are present in s
    bool contains[26] = {};
    for (char c : s) contains[c - 'a'] = true;
    for (char c : t) if (!contains[c - 'a']) {
        cout << -1 << '\n';
        return 0;
    }

    const int n = s.size();
    s += s; // Concatenate s with itself
    vector<array<int, 26>> next(n);
    array<int, 26> last = {};
    iota(last.begin(), last.end(), n);

    for (int i = n - 1; i >= 0; --i) {
        next[i] = last;
        last[s[i] - 'a'] = i;
    }

    int64_t ans = 0;
    int pos = 0;
    for (char c : t) {
        pos = next[pos][c - 'a'] + 1;
        if (pos >= n) pos -= n, ++ans;
    }

    cout << ans * n + pos << '\n';
    return 0;
}
