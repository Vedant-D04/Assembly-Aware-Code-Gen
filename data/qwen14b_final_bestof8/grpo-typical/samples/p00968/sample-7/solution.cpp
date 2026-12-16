#include <bits/stdc++.h>

using namespace std;

using ll = long long;

inline bool is_digit(char c) {
    return '0' <= c && c <= '9';
}

inline int parse_number(const string& s, int start, int& end) {
    int num = 0;
    for (end = start; end < s.size() && is_digit(s[end]); ++end) {
        num = num * 10 + (s[end] - '0');
    }
    return num;
}

bool comp(const string& a, const string& b) {
    int i = 0, j = 0;
    while (i < a.size() || j < b.size()) {
        if (i >= a.size()) return false;
        if (j >= b.size()) return true;

        if (is_digit(a[i]) && is_digit(b[j])) {
            int num_a, num_b;
            int end_a, end_b;
            num_a = parse_number(a, i, end_a);
            num_b = parse_number(b, j, end_b);
            if (num_a != num_b) return num_a > num_b;
            i = end_a;
            j = end_b;
        } else if (is_digit(a[i])) {
            return true;
        } else if (is_digit(b[j])) {
            return false;
        } else {
            if (a[i] != b[j]) return a[i] > b[j];
            ++i;
            ++j;
        }
    }
    return false;
}

int main() {
    cin.tie(0);
    cout.tie(0);
    ios_base::sync_with_stdio(false);

    int n;
    cin >> n;
    vector<string> s(n + 1);
    for (int i = 0; i <= n; ++i) cin >> s[i];

    for (int i = 0; i < n; ++i) {
        cout << (comp(s[i + 1], s[0]) ? '-' : '+') << '\n';
    }

    return 0;
}
