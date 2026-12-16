#include <iostream>
#include <string>
using namespace std;

int main() {
    string s, t;
    cin >> s >> t;
    long long pos = 0, n = s.size(), m = t.size();
    for (long long i = 0; i < m; ++i) {
        while (pos < n && s[pos] != t[i]) ++pos;
        if (pos == n) {
            cout << -1;
            return 0;
        }
        ++pos;
    }
    cout << (m + n - 1) / n;
    return 0;
}
