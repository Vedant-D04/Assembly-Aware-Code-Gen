#include <iostream>
#include <string>

using namespace std;

int main() {
    string s;
    cin >> s;
    long long ans = 0;
    long long tmplength = 0;
    
    for (long long i = 0; i < s.size(); ++i) {
        if ((s[i] ^ 'A') > 3 || (s[i] ^ 'C') > 3 || (s[i] ^ 'G') > 3 || (s[i] ^ 'T') > 3) {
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
