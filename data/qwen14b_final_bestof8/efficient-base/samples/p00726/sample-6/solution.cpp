#include <iostream>
#include <string>
#include <cctype>
#include <stack>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) break;

        stack<int> repeatStack;
        stack<pair<int, int>> rangeStack;
        int pos = 0;
        int len = 0;

        while (pos < s.size()) {
            if (isdigit(s[pos])) {
                int num = 0;
                while (pos < s.size() && isdigit(s[pos])) {
                    num = num * 10 + (s[pos] - '0');
                    ++pos;
                }
                repeatStack.push(num);
                rangeStack.emplace(len, len - 1);
            } else if (s[pos] == '(') {
                ++pos;
            } else if (s[pos] == ')') {
                int start = rangeStack.top().first;
                int end = rangeStack.top().second;
                int repeat = repeatStack.top();
                rangeStack.pop();
                repeatStack.pop();
                len -= (end - start + 1);
                len += (end - start + 1) * repeat;
            } else {
                if (len > i) {
                    cout << s[pos];
                    goto end;
                }
                ++len;
                ++pos;
            }
        }

        if (len <= i) {
            cout << '0';
        }

end:
        cout << '\n';
    }

    return 0;
}
