#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int i;
    while (cin >> s >> i && !(s == "0" && i == 0)) {
        vector<pair<long long, char>> stack;
        long long total_length = 0;
        bool found = false;

        for (int j = 0; j < s.size() && !found; ++j) {
            if (isdigit(s[j])) {
                long long repeat = 0;
                while (j < s.size() && isdigit(s[j])) {
                    repeat = repeat * 10 + (s[j] - '0');
                    ++j;
                }
                --j;
                stack.push_back({repeat, 0});
            } else if (s[j] == '(') {
                stack.push_back({0, '('});
            } else if (s[j] == ')') {
                long long len = 0;
                while (!stack.empty() && stack.back().second != '(') {
                    len += stack.back().first;
                    stack.pop_back();
                }
                stack.pop_back(); // Remove '('
                if (!stack.empty()) {
                    stack.back().first *= len;
                }
            } else {
                long long len = 1;
                if (!stack.empty() && stack.back().second == 0) {
                    len = stack.back().first;
                    stack.pop_back();
                }
                total_length += len;
                if (total_length > i) {
                    found = true;
                    cout << s[j];
                }
                stack.push_back({len, s[j]});
            }
        }

        if (!found) {
            cout << '0';
        }
        cout << '\n';
    }

    return 0;
}
