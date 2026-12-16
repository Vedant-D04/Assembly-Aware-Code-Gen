#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool flag;

long long solve(const string& s, long long I) {
    long long cnt = 0;
    for (int f = 0; !flag && f < s.size(); ++f) {
        if (s[f] >= 'A' && s[f] <= 'Z') {
            while (!flag && f < s.size() && s[f] >= 'A' && s[f] <= 'Z') {
                if (++cnt == I + 1) {
                    cout << s[f] << '\n';
                    flag = true;
                    return cnt;
                }
                ++f;
            }
            --f;
        } else if (s[f] >= '0' && s[f] <= '9') {
            long long num = 0;
            while (s[f] >= '0' && s[f] <= '9') {
                num = num * 10 + s[f] - '0';
                ++f;
            }
            if (s[f] >= 'A' && s[f] <= 'Z') {
                cnt += num;
                if (I + 1 <= cnt && !flag) {
                    cout << s[f] << '\n';
                    flag = true;
                    return cnt;
                }
            } else {
                int l = f + 1;
                int depth = 1;
                while (depth) {
                    if (s[l] == '(') ++depth;
                    else if (s[l] == ')') --depth;
                    ++l;
                }
                --l;
                long long A = solve(s.substr(f + 1, l - f - 1), I - cnt);
                if (I + 1 <= cnt + A * num && !flag) {
                    solve(s.substr(f + 1, l - f - 1), (I - cnt + A) % A);
                }
                cnt += A * num;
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
        flag = false;
        solve(s, I);
        if (!flag) cout << 0 << '\n';
    }
    return 0;
}
