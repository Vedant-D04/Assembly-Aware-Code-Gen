#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    string s, t;
    cin >> s >> t;

    // Check if all characters in t are present in s
    bool char_present[26] = {};
    for (char c : s) char_present[c - 'a'] = true;
    for (char c : t) if (!char_present[c - 'a']) {
        cout << -1 << '\n';
        return 0;
    }

    const int n = s.size();
    vector<array<int, 26>> next_pos(n);
    array<int, 26> last_pos = { n };
    for (int i = n - 1; i >= 0; --i) {
        last_pos[s[i] - 'a'] = i;
        next_pos[i] = last_pos;
    }

    int64_t ans = 0;
    int pos = 0;
    for (char c : t) {
        int idx = c - 'a';
        pos = next_pos[pos][idx] + 1;
        if (pos >= n) pos -= n, ans += n;
    }
    cout << ans + pos << '\n';

    return 0;
}
