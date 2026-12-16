#include <iostream>
#include <string>

using namespace std;

int main(void) {
    string s;
    cin >> s;
    long long ans = 0;
    long long tmplength = 0;
    for (long long i = 0; i < s.size(); i++) {
        if ((s[i] & 0xdf) != 'A' && (s[i] & 0xdf) != 'C' && (s[i] & 0xdf) != 'G' && (s[i] & 0xdf) != 'T') {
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
