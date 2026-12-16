#include <iostream>
#include <string>
#include <cctype>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) break;

        long long pos = 0;
        long long len = 0;
        bool in_number = false;
        int num = 0;
        int repeat = 0;
        int depth = 0;
        int start = 0;

        for (int j = 0; j < s.size(); ++j) {
            char c = s[j];
            if (isdigit(c)) {
                in_number = true;
                num = num * 10 + (c - '0');
            } else {
                if (in_number) {
                    repeat = num;
                    num = 0;
                    in_number = false;
                }
                if (c == '(') {
                    if (depth == 0) start = j + 1;
                    depth++;
                } else if (c == ')') {
                    depth--;
                    if (depth == 0) {
                        string sub = s.substr(start, j - start);
                        len += repeat * sub.size();
                        if (pos + repeat * sub.size() > i) {
                            int idx = (i - pos) % sub.size();
                            cout << sub[idx] << '\n';
                            goto next;
                        }
                        pos += repeat * sub.size();
                    }
                } else {
                    len++;
                    if (pos == i) {
                        cout << c << '\n';
                        goto next;
                    }
                    pos++;
                }
            }
        }

        if (pos <= i) {
            cout << '0' << '\n';
        }

next:;
    }

    return 0;
}
