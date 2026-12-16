#include <bits/stdc++.h>
using namespace std;

const int N = 55;

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    string s;
    cin >> s;

    int ans = 0;
    for (int i = 0; i <= n - 3; ++i) {
        ans += (s[i] == 'A') && (s[i+1] == 'B') && (s[i+2] == 'C');
    }

    cout << ans << '\n';

    return 0;
}
