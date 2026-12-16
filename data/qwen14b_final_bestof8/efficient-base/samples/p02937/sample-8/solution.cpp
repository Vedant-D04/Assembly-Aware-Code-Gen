#include <iostream>
#include <string>
using namespace std;

typedef unsigned long long ull;

bool is_subsequence(const string &s, const string &t) {
    size_t j = 0;
    for (size_t i = 0; i < s.size() && j < t.size(); ++i) {
        if (s[i] == t[j]) {
            ++j;
        }
    }
    return j == t.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;

    ull len_s = s.size();
    ull len_t = t.size();

    if (len_t > len_s * 100) {
        cout << "-1\n";
        return 0;
    }

    for (ull i = 1; i <= 100; ++i) {
        if (is_subsequence(s.substr(0, min(len_s, len_t * i % len_s)), t)) {
            cout << i * len_s + len_t * i / len_s - (len_t * i % len_s != 0 ? 1 : 0) << "\n";
            return 0;
        }
    }

    cout << "-1\n";
    return 0;
}
