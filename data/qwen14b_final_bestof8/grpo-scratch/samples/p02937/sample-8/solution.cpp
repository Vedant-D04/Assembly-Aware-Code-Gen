#include <iostream>
#include <string>

using namespace std;

bool isSubsequence(const string& s, const string& t) {
    int j = 0;
    for (char c : s) {
        if (c == t[j]) {
            ++j;
        }
        if (j == t.size()) {
            return true;
        }
    }
    return false;
}

int main() {
    string s, t;
    cin >> s >> t;

    long long len_s = s.size();
    long long len_t = t.size();

    // If t is longer than s repeated 10^100 times, it's impossible to be a subsequence
    if (len_t > 100 * len_s) {
        cout << -1 << endl;
        return 0;
    }

    // Check if t is a subsequence of s repeated multiple times
    for (long long i = 1; i <= 100 * len_s; ++i) {
        if (isSubsequence(s.substr(0, i % len_s), t)) {
            cout << i << endl;
            return 0;
        }
    }

    cout << -1 << endl;
    return 0;
}
