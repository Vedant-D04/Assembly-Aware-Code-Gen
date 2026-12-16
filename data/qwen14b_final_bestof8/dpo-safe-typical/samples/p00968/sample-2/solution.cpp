#include <bits/stdc++.h>
using namespace std;

inline bool is_digit(char c) {
    return '0' <= c && c <= '9';
}

inline bool is_letter(char c) {
    return ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z');
}

inline int parse_num(const string& s, int k, int& end) {
    int num = 0;
    for (; k < s.size() && is_digit(s[k]); ++k) {
        num = num * 10 + (s[k] - '0');
    }
    end = k;
    return num;
}

bool compare(const string& a, const string& b) {
    int ka = 0, kb = 0;
    while (ka < a.size() && kb < b.size()) {
        if (is_digit(a[ka])) {
            if (!is_digit(b[kb])) return true;
            int na, nb;
            ka = parse_num(a, ka, na);
            kb = parse_num(b, kb, nb);
            if (na != nb) return na > nb;
        } else {
            if (is_digit(b[kb])) return false;
            if (a[ka] != b[kb]) return a[ka] > b[kb];
            ++ka;
            ++kb;
        }
    }
    return a.size() > b.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> files(n + 1);
    for (auto& f : files) cin >> f;

    for (int i = 1; i <= n; ++i) {
        cout << (compare(files[0], files[i]) ? '-' : '+') << '\n';
    }

    return 0;
}
