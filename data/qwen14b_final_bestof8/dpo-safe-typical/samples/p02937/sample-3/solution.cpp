#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    string s, t;
    cin >> s >> t;

    // Check if all characters in t are present in s
    bool char_map[26] = {false};
    for (char c : s) {
        char_map[c - 'a'] = true;
    }
    for (char c : t) {
        if (!char_map[c - 'a']) {
            cout << "-1\n";
            return 0;
        }
    }

    const int n = s.size();
    vector<vector<int>> d(n, vector<int>(26, -1));
    for (int i = n - 1; i >= 0; --i) {
        d[i] = d[i + 1];
        d[i][s[i] - 'a'] = i;
    }

    int64_t ans = 0;
    int pos = 0;
    for (char c : t) {
        pos = d[pos][c - 'a'];
        if (pos == -1) {
            pos = d[0][c - 'a'];
            if (pos == -1) {
                cout << "-1\n";
                return 0;
            }
            ans += n;
        }
        pos++;
    }
    cout << ans + pos << '\n';

    return 0;
}
