#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

inline bool is_digit(char c) {
    return c >= '0' && c <= '9';
}

inline int parse_number(const string& s, int& pos) {
    int num = 0;
    while (pos < s.size() && is_digit(s[pos])) {
        num = num * 10 + (s[pos++] - '0');
    }
    return num;
}

bool compare(const string& a, const string& b) {
    int i = 0, j = 0;
    while (i < a.size() || j < b.size()) {
        if (i == a.size()) return false;
        if (j == b.size()) return true;

        if (is_digit(a[i]) && is_digit(b[j])) {
            int num_a = parse_number(a, i);
            int num_b = parse_number(b, j);
            if (num_a != num_b) return num_a > num_b;
        } else if (is_digit(a[i])) {
            return true;
        } else if (is_digit(b[j])) {
            return false;
        } else if (a[i] != b[j]) {
            return a[i] > b[j];
        }
        ++i;
        ++j;
    }
    return false;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;
    vector<string> s(n + 1);
    for (int i = 0; i <= n; ++i) {
        cin >> s[i];
    }

    for (int i = 0; i < n; ++i) {
        cout << (compare(s[0], s[i + 1]) ? '-' : '+') << '\n';
    }

    return 0;
}
