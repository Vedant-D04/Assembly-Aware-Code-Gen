#include <iostream>
#include <string>
#include <sstream>

using namespace std;

class Decompressor {
public:
    bool flag = false;
    int solve(const string &s, int I) {
        int cnt = 0;
        for (int i = 0; !flag && i < s.size(); ++i) {
            if (isalpha(s[i])) {
                while (!flag && i < s.size() && isalpha(s[i])) {
                    if (I == cnt++) {
                        cout << s[i] << '\n';
                        flag = true;
                    }
                    ++i;
                }
                --i;
            } else if (isdigit(s[i])) {
                int num = 0;
                while (isdigit(s[i])) {
                    num = num * 10 + s[i] - '0';
                    ++i;
                }
                if (isalpha(s[i])) {
                    if (I <= cnt + num) {
                        cout << s[i] << '\n';
                        flag = true;
                    }
                    cnt += num;
                } else {
                    int l = i + 1, d = 1;
                    while (d) {
                        if (s[l] == '(') d++;
                        else if (s[l] == ')') d--;
                        ++l;
                    }
                    int A = solve(s.substr(i + 1, l - i - 1), I - cnt);
                    if (I <= cnt + A * num) {
                        solve(s.substr(i + 1, l - i - 1), (I - cnt + A - 1) % A + 1);
                    }
                    cnt += A * num;
                    i = l - 1;
                }
            }
        }
        return cnt;
    }
};

int main() {
    Decompressor decompressor;
    string s;
    int I;
    while (cin >> s >> I && s != "0") {
        decompressor.flag = false;
        decompressor.solve(s, I + 1);
        if (!decompressor.flag) cout << 0 << '\n';
    }
}
