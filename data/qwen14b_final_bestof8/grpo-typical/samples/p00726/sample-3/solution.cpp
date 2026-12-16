#include <iostream>
#include <string>
using namespace std;

inline bool is_letter(char c) {
    return c >= 'A' && c <= 'Z';
}

inline bool is_digit(char c) {
    return c >= '0' && c <= '9';
}

long long solve(const string& s, long long I) {
    long long cnt = 0;
    int f = 0;
    while (f < s.size()) {
        if (is_letter(s[f])) {
            do {
                f++;
                cnt++;
                if (I == cnt) {
                    cout << s[f - 1] << '\n';
                    return cnt;
                }
            } while (f < s.size() && is_letter(s[f]));
            f--;
        } else if (is_digit(s[f])) {
            long long now = 0;
            while (is_digit(s[f])) {
                now = now * 10 + s[f] - '0';
                f++;
            }
            if (is_letter(s[f])) {
                cnt += now;
                if (I <= cnt) {
                    cout << s[f] << '\n';
                    return cnt;
                }
            } else {
                int l = f + 1;
                int d = 1;
                while (d) {
                    if (s[l] == '(') d++;
                    else if (s[l] == ')') d--;
                    l++;
                }
                l--;
                long long A = solve(s.substr(f + 1, l - f - 1), I - cnt);
                if (I <= cnt + A * now) {
                    solve(s.substr(f + 1, l - f - 1), (I - cnt + A - 1) % A + 1);
                }
                cnt += A * now;
                f = l;
            }
        }
    }
    return cnt;
}

int main() {
    string s;
    long long I;
    while (cin >> s >> I, s != "0") {
        if (solve(s, I) < I + 1) {
            cout << 0 << '\n';
        }
    }
    return 0;
}
