#include <iostream>
#include <string>

using namespace std;

inline bool is_acgt(char c) {
    return c == 'A' || c == 'C' || c == 'G' || c == 'T';
}

int main() {
    string s;
    cin >> s;
    long long ans = 0;
    long long tmplength = 0;
    for (long long i = 0; i < s.size(); ++i) {
        if (!is_acgt(s[i])) {
            ans = max(ans, tmplength);
            tmplength = 0;
        } else {
            ++tmplength;
        }
    }
    ans = max(ans, tmplength);
    cout << ans << '\n';
    return 0;
}
