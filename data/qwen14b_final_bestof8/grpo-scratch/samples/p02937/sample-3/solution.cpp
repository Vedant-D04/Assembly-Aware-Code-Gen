#include <iostream>
#include <string>

using namespace std;

bool isSubsequence(const string& s, const string& t) {
    int j = 0;
    for (int i = 0; i < s.size() && j < t.size(); ++i) {
        if (s[i] == t[j]) {
            ++j;
        }
    }
    return j == t.size();
}

int main() {
    string s, t;
    cin >> s >> t;

    if (s.empty() || t.empty()) {
        cout << -1 << endl;
        return 0;
    }

    long long len_s = s.size();
    long long len_t = t.size();

    if (len_t > len_s * 100) {
        cout << -1 << endl;
        return 0;
    }

    string repeated_s = s;
    while (repeated_s.size() < len_t) {
        repeated_s += s;
    }

    long long i = len_t;
    while (i <= len_s * 100) {
        if (isSubsequence(repeated_s.substr(0, i), t)) {
            cout << i << endl;
            return 0;
        }
        ++i;
    }

    cout << -1 << endl;
    return 0;
}
