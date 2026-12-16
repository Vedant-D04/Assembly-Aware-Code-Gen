#include <iostream>
#include <string>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    int m = s.size();
    int n = t.size();

    // We need to check if t is a subsequence of the concatenation of k copies of s
    // The maximum number of copies we need to check is n / m + 1
    int max_copies = n / m + 1;
    int length = max_copies * m;

    int ti = 0; // Index for string t
    for (int i = 0; i < length && ti < n; ++i) {
        if (s[i % m] == t[ti]) {
            ++ti;
        }
    }

    if (ti == n) {
        cout << length << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}
