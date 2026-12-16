#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    string s, t;
    cin >> s >> t;

    // Check if all characters of t are in s
    bool char_in_s[26] = {};
    for (char c : s) {
        char_in_s[c - 'a'] = true;
    }
    for (char c : t) {
        if (!char_in_s[c - 'a']) {
            cout << -1 << '\n';
            return 0;
        }
    }

    const int n = s.size();
    s += s;
    vector<array<int, 26>> d(n);
    array<int, 26> a;
    for (int i = 0; i < 26; ++i) a[i] = n;
    for (int i = n - 1; i >= 0; --i) {
        a[s[i] - 'a'] = i;
        d[i] = a;
    }

    int64_t ans = 0;
    int pos = 0;
    for (char c : t) {
        int idx = c - 'a';
        pos = d[pos][idx] + 1;
        if (pos >= n) pos -= n, ans += n;
    }
    cout << ans + pos << '\n';

    return 0;
}
