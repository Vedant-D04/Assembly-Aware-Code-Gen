#include <iostream>
#include <string>
using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    long long n = s.size();
    long long m = t.size();

    // Check if t can be a subsequence of s repeated enough times
    long long i = 0;
    long long pos = 0;
    while (pos < m) {
        bool found = false;
        for (long long j = 0; j < n && pos < m; ++j) {
            if (s[j] == t[pos]) {
                ++pos;
                found = true;
            }
        }
        if (!found) {
            cout << -1 << endl;
            return 0;
        }
        ++i;
    }

    cout << i * n << endl;
    return 0;
}
