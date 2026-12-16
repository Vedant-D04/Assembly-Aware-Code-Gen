#include <iostream>
#include <string>
using namespace std;

bool flag;

long long solve(const string& s, long long I, long long& cnt) {
    for (size_t f = 0; !flag && f < s.size(); ++f) {
        if (s[f] >= 'A' && s[f] <= 'Z') {
            while (!flag && f < s.size() && s[f] >= 'A' && s[f] <= 'Z') {
                ++f, ++cnt;
                if (I == cnt) {
                    cout << s[f - 1] << '\n';
                    flag = true;
                }
            }
            --f;
        } else if (s[f] >= '0' && s[f] <= '9') {
            long long now = 0;
            while (s[f] >= '0' && s[f] <= '9') {
                now = now * 10 + s[f] - '0';
                ++f;
            }
            if (s[f] >= 'A' && s[f] <= 'Z') {
                cnt += now;
                if (I <= cnt && !flag) {
                    cout << s[f] << '\n';
                    flag = true;
                }
            } else {
                size_t l = f + 1;
                int d = 1;
                while (d) {
                    if (s[l] == '(') ++d;
                    else if (s[l] == ')') --d;
                    ++l;
                }
                --l;
                long long A = solve(s.substr(f + 1, l - f - 1), I - cnt, cnt);
                if (I <= cnt + A * now && !flag) {
                    solve(s.substr(f + 1, l - f - 1), (I - cnt) % A, cnt);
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
    while (cin >> s >> I && s != "0") {
        flag = false;
        long long dummy_cnt = 0;
        solve(s, I + 1, dummy_cnt);
        if (!flag) cout << 0 << '\n';
    }
}
