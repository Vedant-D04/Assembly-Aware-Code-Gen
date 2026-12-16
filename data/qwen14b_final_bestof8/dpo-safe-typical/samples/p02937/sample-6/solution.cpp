#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    string s, t;
    cin >> s >> t;

    // Check if all characters in t are present in s
    bool char_present[26] = {false};
    for (char c : s) {
        char_present[c - 'a'] = true;
    }
    for (char c : t) {
        if (!char_present[c - 'a']) {
            cout << -1 << '\n';
            return 0;
        }
    }

    const int n = s.size();
    s += s;
    int64_t ans = 0;
    int pos = 0;

    for (char c : t) {
        int idx = c - 'a';
        pos = s.find(c, pos);
        if (pos == string::npos) {
            pos = s.find(c);
            ans += n;
        }
        pos++;
    }

    cout << ans + pos << '\n';

    return 0;
}
