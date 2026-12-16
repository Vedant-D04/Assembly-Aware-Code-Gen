#include <iostream>
#include <string>
using namespace std;

bool flag;

int main() {
    string s;
    int I;
    while (cin >> s >> I, s != "0") {
        flag = false;
        int cnt = 0;
        for (int f = 0; !flag && f < s.size(); ++f) {
            if (s[f] >= 'A' && s[f] <= 'Z') {
                while (!flag && f < s.size() && s[f] >= 'A' && s[f] <= 'Z') {
                    if (I == cnt) {
                        cout << s[f] << '\n';
                        flag = true;
                        break;
                    }
                    ++f;
                    ++cnt;
                }
                --f;
            } else if (s[f] >= '0' && s[f] <= '9') {
                int num = 0;
                while (f < s.size() && s[f] >= '0' && s[f] <= '9') {
                    num = num * 10 + s[f] - '0';
                    ++f;
                }
                if (s[f] >= 'A' && s[f] <= 'Z') {
                    cnt += num;
                    if (I < cnt) {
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
                    l--;
                    int A = 0;
                    for (int i = 0; i < num; ++i) {
                        for (int j = f + 1; j < l; ++j) {
                            if (I == cnt) {
                                cout << s[j] << '\n';
                                flag = true;
                                break;
                            }
                            ++cnt;
                        }
                        if (flag) break;
                    }
                    f = l;
                }
            }
        }
        if (!flag) cout << 0 << '\n';
    }
    return 0;
}
