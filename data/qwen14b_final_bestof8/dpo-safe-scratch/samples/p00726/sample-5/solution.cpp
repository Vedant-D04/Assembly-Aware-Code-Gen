#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <cctype>

using namespace std;

string expand(const string &s) {
    stack<pair<string, int>> stk;
    string result;
    for (int i = 0; i < s.size(); ++i) {
        if (isdigit(s[i])) {
            int num = s[i] - '0';
            while (isdigit(s[i + 1])) {
                num = num * 10 + (s[++i] - '0');
            }
            stk.push({result, num});
            result.clear();
        } else if (s[i] == '(') {
            stk.push({result, 0});
            result.clear();
        } else if (s[i] == ')') {
            auto [prev, repeat] = stk.top();
            stk.pop();
            for (int j = 0; j < repeat; ++j) {
                prev += result;
            }
            result = move(prev);
        } else {
            result += s[i];
        }
    }
    return result;
}

int main() {
    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) break;
        string expanded = expand(s);
        if (i >= expanded.size()) {
            cout << "0\n";
        } else {
            cout << expanded[i] << "\n";
        }
    }
    return 0;
}
