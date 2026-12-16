#include <iostream>
#include <string>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    int n = s.size(), m = t.size();
    int j = 0;

    // Try to find t as a subsequence in s repeated many times
    for (long long i = 0; i < 1e18 && j < m; ++i) {
        for (int k = 0; k < n && j < m; ++k) {
            if (s[k] == t[j]) {
                ++j;
            }
        }
    }

    if (j == m) {
        cout << (n * (j - 1) + (j > 0 ? (t[j - 1] == s[n - 1] ? 1 : 0) : 0)) << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}
