#include <iostream>
#include <string>

using namespace std;

int main() {
    string s;
    cin >> s;
    int ans = 0, tmplength = 0;
    for (int i = 0; i < s.size(); ++i) {
        if (s[i] != 'A' && s[i] != 'C' && s[i] != 'G' && s[i] != 'T') {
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
