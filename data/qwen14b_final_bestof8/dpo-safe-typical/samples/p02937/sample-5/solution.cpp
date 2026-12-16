#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;

    // Check if all characters of t are in s
    bool contains[26] = {};
    for (char c : s) contains[c - 'a'] = true;
    for (char c : t) {
        if (!contains[c - 'a']) {
            cout << -1 << '\n';
            return 0;
        }
    }

    s += s;
    const int n = s.size();

    int64_t ans = 0;
    int pos = 0;
    int idx;
    for (char c : t) {
        idx = c - 'a';
        while (pos < n && s[pos] != c) ++pos;
        if (pos == n) {
            ans += n;
            pos = s.find(c);
            if (pos == string::npos) {
                cout << -1 << '\n';
                return 0;
            }
        }
        ++pos;
    }
    cout << ans + pos << '\n';

    return 0;
}
