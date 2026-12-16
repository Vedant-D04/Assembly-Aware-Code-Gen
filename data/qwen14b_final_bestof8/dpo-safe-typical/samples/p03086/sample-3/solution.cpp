#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int ans = 0, tmplength = 0;
    for (char c : s) {
        tmplength = (c == 'A' || c == 'C' || c == 'G' || c == 'T') ? tmplength + 1 : 0;
        ans = max(ans, tmplength);
    }
    cout << ans << '\n';
    return 0;
}
