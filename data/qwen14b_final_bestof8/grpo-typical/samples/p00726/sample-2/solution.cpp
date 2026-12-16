#include <iostream>
#include <string>
using namespace std;

inline long long solve(const string &s, long long I, bool &flag) {
    long long cnt = 0;
    for (int f = 0; !flag && f < s.size(); ++f) {
        if (s[f] >= 'A' && s[f] <= 'Z') {
            while (!flag && f < s.size() && s[f] >= 'A' && s[f] <= 'Z') {
                f++, cnt++;
                if (I == cnt) {
                    cout << s[f - 1] << '\n';
                    flag = true;
                }
            }
            f--;
        } else if (s[f] >= '0' && s[f] <= '9') {
            long long now = 0;
            while (s[f] >= '0' && s[f] <= '9') now = now * 10 + s[f] - '0', f++;
            if (s[f] >= 'A' && s[f] <= 'Z') {
                cnt += now;
                if (I <= cnt && !flag) {
                    cout << s[f] << '\n';
                    flag = true;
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
                long long A = solve(s, f + 1, l - f - 1, I - cnt, flag);
                if (I <= cnt + A * now && !flag) {
                    solve(s, f + 1, l - f - 1, (I - cnt + A - 1) % A + 1, flag);
                }
                cnt += A * now;
                f = l;
            }
        }
    }
    return cnt;
}

inline long long solve(const string &s, int start, int end, long long I, bool &flag) {
    long long cnt = 0;
    for (int f = start; !flag && f <= end; ++f) {
        if (s[f] >= 'A' && s[f] <= 'Z') {
            while (!flag && f <= end && s[f] >= 'A' && s[f] <= 'Z') {
                f++, cnt++;
                if (I == cnt) {
                    cout << s[f - 1] << '\n';
                    flag = true;
                }
            }
            f--;
        } else if (s[f] >= '0' && s[f] <= '9') {
            long long now = 0;
            while (s[f] >= '0' && s[f] <= '9') now = now * 10 + s[f] - '0', f++;
            if (s[f] >= 'A' && s[f] <= 'Z') {
                cnt += now;
                if (I <= cnt && !flag) {
                    cout << s[f] << '\n';
                    flag = true;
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
                long long A = solve(s, f + 1, l - 1, I - cnt, flag);
                if (I <= cnt + A * now && !flag) {
                    solve(s, f + 1, l - 1, (I - cnt + A - 1) % A + 1, flag);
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
        bool flag = false;
        solve(s, 0, s.size() - 1, I + 1, flag);
        if (!flag) cout << 0 << '\n';
    }
    return 0;
}
