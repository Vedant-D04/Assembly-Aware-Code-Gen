#include <iostream>
#include <string>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    int m = s.size(), n = t.size();
    int pi[n + 1] = {0};

    // Compute prefix function for t
    for (int i = 2, j = 0; i <= n; ++i) {
        while (j > 0 && t[i - 1] != t[j])
            j = pi[j];
        if (t[i - 1] == t[j])
            ++j;
        pi[i] = j;
    }

    // KMP search for t in s repeated many times
    long long i = 0, j = 0;
    while (i < 10000000000LL * m) {
        if (s[i % m] == t[j]) {
            ++j;
            if (j == n) {
                cout << (i - n + 1) / m + 1;
                return 0;
            }
        } else if (j > 0) {
            j = pi[j];
        }
        ++i;
    }

    cout << -1;
    return 0;
}
