#include <bits/stdc++.h>
using namespace std;

inline bool isABC(const string& s, int i) {
    return s[i] == 'A' && s[i + 1] == 'B' && s[i + 2] == 'C';
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;
    string s;
    cin >> s;

    int ans = 0;
    for(int i = 0; i <= n - 3; ++i) {
        if(isABC(s, i)) {
            ++ans;
        }
    }

    cout << ans << '\n';
    return 0;
}
