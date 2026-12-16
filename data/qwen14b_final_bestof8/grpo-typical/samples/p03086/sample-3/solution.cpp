#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    string s;
    cin >> s;
    int ans = 0;
    int tmplength = 0;
    for (char c : s) {
        if (c != 'A' && c != 'C' && c != 'G' && c != 'T') {
            ans = max(ans, tmplength);
            tmplength = 0;
        } else {
            tmplength++;
        }
    }
    ans = max(ans, tmplength);
    cout << ans << '\n';
    return 0;
}
