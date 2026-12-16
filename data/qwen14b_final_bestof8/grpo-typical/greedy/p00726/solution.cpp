#include <iostream>
#include <string>
using namespace std;

bool solve(const string& s, long long I, bool& found) {
    long long cnt = 0;
    for (int f = 0; !found && f < s.size(); ++f) {
        if (s[f] >= 'A' && s[f] <= 'Z') {
            while (!found && f < s.size() && s[f] >= 'A' && s[f] <= 'Z') {
                ++f;
                ++cnt;
                if (I == cnt) {
                    cout << s[f - 1] << '\n';
                    found = true;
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
                if (I <= cnt && !found) {
                    cout << s[f] << '\n';
                    found = true;
                }
            } else {
                int l = f + 1;
                int d = 1;
                while (d) {
                    if (s[l] == '(') ++d;
                    else if (s[l] == ')') --d;
                    ++l;
                }
                --l;
                long long A = solve(s.substr(f + 1, l - f - 1), I - cnt, found);
                if (I <= cnt + A * now && !found) {
                    solve(s.substr(f + 1, l - f - 1), (I - cnt + A - 1) % A + 1, found);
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
        bool found = false;
        solve(s, I + 1, found);
        if (!found) cout << 0 << '\n';
    }
    return 0;
}
