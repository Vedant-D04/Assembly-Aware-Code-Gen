#include <iostream>
#include <string>

using namespace std;

int main() {
    string s;
    cin >> s;
    long long ans = 0;
    long long tmplength = 0;
    long long i = 0;
    long long n = s.size();

    // Unroll the loop slightly
    while (i < n) {
        bool is_acgt = ((s[i] - 'A') & 31) <= 3; // Bitwise check for 'A', 'C', 'G', 'T'
        if (!is_acgt) {
            if (tmplength > ans) ans = tmplength;
            tmplength = 0;
        } else {
            tmplength++;
        }
        i++;
    }

    if (tmplength > ans) ans = tmplength;
    cout << ans << '\n';
    return 0;
}
