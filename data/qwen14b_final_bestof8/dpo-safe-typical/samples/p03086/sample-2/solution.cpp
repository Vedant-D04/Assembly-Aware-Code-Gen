#include <iostream>
#include <string>

using namespace std;

inline void CHMAX(long long & a, const long long b) { a = (a < b) ? b : a; }

int main(void) {
    string s;
    cin >> s;
    long long ans = 0;
    long long tmplength = 0;
    for (long long i = 0; i < s.size(); ++i) {
        if (s[i] != 'A' && s[i] != 'C' && s[i] != 'G' && s[i] != 'T') {
            CHMAX(ans, tmplength);
            tmplength = 0;
        } else {
            ++tmplength;
        }
    }
    CHMAX(ans, tmplength);
    cout << ans << '\n';
    return 0;
}
