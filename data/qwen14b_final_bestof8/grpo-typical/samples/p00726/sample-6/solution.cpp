#include <iostream>
#include <string>
#include <cctype>

using namespace std;

inline bool is_letter(char c) {
    return c >= 'A' && c <= 'Z';
}

inline bool is_digit(char c) {
    return c >= '0' && c <= '9';
}

inline long long solve(const string& s, long long I) {
    long long cnt = 0;
    int f = 0;
    while (f < s.size()) {
        if (is_letter(s[f])) {
            while (f < s.size() && is_letter(s[f])) {
                if (++cnt == I + 1) {
                    cout << s[f] << '\n';
                    return cnt;
                }
                f++;
            }
        } else if (is_digit(s[f])) {
            long long num = 0;
            while (f < s.size() && is_digit(s[f])) {
                num = num * 10 + s[f] - '0';
                f++;
            }
            if (is_letter(s[f])) {
                cnt += num;
                if (I + 1 <= cnt) {
                    cout << s[f] << '\n';
                    return cnt;
                }
                f++;
            } else {
                int l = f + 1;
                int depth = 1;
                while (depth) {
                    if (s[l] == '(') depth++;
                    else if (s[l] == ')') depth--;
                    l++;
                }
                long long A = solve(string_view(s).substr(f + 1, l - f - 2), I + 1 - cnt);
                if (I + 1 <= cnt + A * num) {
                    solve(string_view(s).substr(f + 1, l - f - 2), (I + 1 - cnt + A - 1) % A);
                }
                cnt += A * num;
                f = l;
            }
        } else {
            f++;
        }
    }
    return cnt;
}

int main() {
    string s;
    long long I;
    while (cin >> s >> I && !(s == "0" && I == 0)) {
        if (solve(s, I) <= I) {
            cout << 0 << '\n';
        }
    }
    return 0;
}
