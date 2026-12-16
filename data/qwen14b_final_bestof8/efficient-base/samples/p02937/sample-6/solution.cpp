#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;

    int n = s.size();
    int m = t.size();

    if (m > n * 100) {
        cout << "-1\n";
        return 0;
    }

    int ti = 0; // Index for t
    int repeat = 0; // Number of times s has been repeated

    for (int si = 0; ; ++si) {
        if (ti == m) {
            break;
        }
        if (s[si] == t[ti]) {
            ++ti;
        }
        if (si == n - 1) {
            ++repeat;
            si = -1; // Reset si to start of s again
        }
    }

    if (ti == m) {
        cout << (repeat * n + si + 1) << "\n";
    } else {
        cout << "-1\n";
    }

    return 0;
}
