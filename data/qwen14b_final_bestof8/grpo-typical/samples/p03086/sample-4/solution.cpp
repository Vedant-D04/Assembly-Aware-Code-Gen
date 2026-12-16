#include <iostream>
#include <string>

using namespace std;

int main() {
    string s;
    cin >> s;
    long long ans = 0;
    long long tmplength = 0;
    for (long long i = 0; i < s.size(); ++i) {
        if ((s[i] & 0xDF) != 'A' && (s[i] & 0xDF) != 'C' && (s[i] & 0xDF) != 'G' && (s[i] & 0xDF) != 'T') {
            if (tmplength > ans) ans = tmplength;
            tmplength = 0;
        } else {
            ++tmplength;
        }
    }
    if (tmplength > ans) ans = tmplength;
    cout << ans << '\n';
    return 0;
}
