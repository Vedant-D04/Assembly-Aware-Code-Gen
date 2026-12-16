#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    string s, t;
    cin >> s >> t;
    
    // Check if all characters in t are present in s
    set<char> q(s.begin(), s.end());
    for (auto x : t) {
        if (!q.count(x)) {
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
        while (true) {
            pos++;
            if (pos >= 2 * n) {
                pos -= 2 * n;
                ans += n;
            }
            if (s[pos] == c) break;
        }
    }
    
    cout << ans + pos + 1 << '\n';
    return 0;
}
