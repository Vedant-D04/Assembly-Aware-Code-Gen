#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

int main() {
    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) break;
        vector<pair<int, int>> stack;
        stack.emplace_back(1, 0);
        int pos = 0;
        long long len = 0;
        bool found = false;
        while (pos < s.size()) {
            if (isdigit(s[pos])) {
                int num = 0;
                while (pos < s.size() && isdigit(s[pos])) {
                    num = num * 10 + (s[pos] - '0');
                    ++pos;
                }
                stack.push_back({num, len});
            } else if (s[pos] == '(') {
                ++pos;
                stack.emplace_back(1, len);
            } else if (s[pos] == ')') {
                auto [rep, start] = stack.back();
                stack.pop_back();
                len = start + rep * (len - start);
                ++pos;
            } else {
                if (len == i) {
                    cout << s[pos];
                    found = true;
                    break;
                }
                ++len;
                ++pos;
            }
        }
        if (!found) cout << '0';
        cout << '\n';
    }
    return 0;
}
