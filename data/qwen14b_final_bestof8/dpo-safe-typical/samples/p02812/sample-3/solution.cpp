#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 1000;

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, ans = 0;
    cin >> n;
    string s;
    cin >> s;

    for(int i = 0; i < n - 2;) {
        if(s[i] == 'A' && s[i + 1] == 'B' && s[i + 2] == 'C') {
            ++ans;
            i += 3; // Skip past the found "ABC"
        } else {
            ++i;
        }
    }

    cout << ans << '\n';
    return 0;
}
