#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool flag = false;

long long solve(const string& s, long long I, long long pos = 0) {
    long long cnt = 0;
    for (; !flag && pos < s.size(); ++pos) {
        if (s[pos] >= 'A' && s[pos] <= 'Z') {
            while (!flag && pos < s.size() && s[pos] >= 'A' && s[pos] <= 'Z') {
                ++pos;
                ++cnt;
                if (I == cnt) {
                    cout << char(s[pos - 1]) << '\n';
                    flag = true;
                }
            }
            --pos;
        } else if (s[pos] >= '0' && s[pos] <= '9') {
            long long num = 0;
            while (s[pos] >= '0' && s[pos] <= '9') {
                num = num * 10 + s[pos] - '0';
                ++pos;
            }
            if (s[pos] >= 'A' && s[pos] <= 'Z') {
                cnt += num;
                if (I <= cnt && !flag) {
                    cout << s[pos] << '\n';
                    flag = true;
                }
            } else {
                int start = pos + 1;
                int depth = 1;
                while (depth > 0) {
                    if (s[start] == '(') ++depth;
                    else if (s[start] == ')') --depth;
                    ++start;
                }
                --start;
                long long subCnt = solve(s, I - cnt, pos + 1);
                if (I <= cnt + subCnt * num && !flag) {
                    solve(s, (I - cnt + subCnt - 1) % subCnt + 1, pos + 1);
                }
                cnt += subCnt * num;
                pos = start;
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
        solve(s, I + 1);
        if (!flag) cout << 0 << '\n';
    }
    return 0;
}
