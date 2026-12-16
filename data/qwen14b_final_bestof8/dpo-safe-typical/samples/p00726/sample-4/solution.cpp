#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

bool flag;
long long solve(const vector<char>& s, long long I) {
    long long cnt = 0;
    for (int f = 0; !flag && f < s.size(); ++f) {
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
                int l = f + 1;
                int d = 1;
                while (d) {
                    if (s[l] == '(') ++d;
                    else if (s[l] == ')') --d;
                    ++l;
                }
                --l;
                long long A = solve(vector<char>(s.begin() + f + 1, s.begin() + l), I - cnt);
                if (I <= cnt + A * now && !flag) {
                    solve(vector<char>(s.begin() + f + 1, s.begin() + l), (I - cnt + A - 1) % A + 1);
                }
                cnt += A * now;
                f = l;
            }
        }
    }
    return cnt;
}

int main() {
    string input;
    long long I;
    while (cin >> input >> I, !(input == "0" && I == 0)) {
        flag = false;
        solve(vector<char>(input.begin(), input.end()), I + 1);
        if (!flag) cout << 0 << '\n';
    }
    return 0;
}
