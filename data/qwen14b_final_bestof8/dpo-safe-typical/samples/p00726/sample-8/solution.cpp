#include <iostream>
#include <string>
using namespace std;

string expand(const string& s, int pos, int& len) {
    string res = "";
    while (pos < len && s[pos] != ')') {
        if (s[pos] >= 'A' && s[pos] <= 'Z') {
            res += s[pos++];
        } else {
            int num = 0;
            while (pos < len && s[pos] >= '0' && s[pos] <= '9') {
                num = num * 10 + s[pos++] - '0';
            }
            if (pos < len && s[pos] >= 'A' && s[pos] <= 'Z') {
                res += string(num, s[pos++]);
            } else if (pos < len && s[pos] == '(') {
                string inner = expand(s, pos + 1, len);
                pos = len; // Mark as end to prevent further processing
                for (int i = 0; i < num; ++i) {
                    res += inner;
                }
            }
        }
    }
    if (pos < len && s[pos] == ')') pos++;
    return res;
}

int main() {
    string s;
    int i;
    while (cin >> s >> i, s != "0") {
        int len = s.size();
        string expanded = expand(s, 0, len);
        if (i < expanded.size()) {
            cout << expanded[i] << '\n';
        } else {
            cout << '0' << '\n';
        }
    }
    return 0;
}
