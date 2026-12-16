#include <iostream>
#include <cstdio>
#include <string>
#include <stack>
#include <cctype>

using namespace std;

void uncompress(const string& s, int index, char& result) {
    stack<pair<int, int>> st; // pair<current_index, repetition_count>
    int current_index = 0;
    int n = s.size();
    for (int i = 0; i < n; ++i) {
        if (isdigit(s[i])) {
            int num = 0;
            while (i < n && isdigit(s[i])) {
                num = num * 10 + (s[i] - '0');
                ++i;
            }
            --i;
            st.push({current_index, num});
            current_index *= num;
        } else if (s[i] == ')') {
            auto [start_index, rep_count] = st.top();
            st.pop();
            int len = current_index - start_index;
            current_index = start_index;
            if (index >= current_index && index < current_index + len * rep_count) {
                int offset = (index - current_index) % len;
                uncompress(s, offset + start_index, result);
                return;
            }
            current_index += len * rep_count;
        } else {
            if (index == current_index) {
                result = s[i];
                return;
            }
            ++current_index;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int index;
    while (cin >> s >> index) {
        if (s == "0" && index == 0) break;
        char result = '0';
        uncompress(s, index, result);
        cout << result << '\n';
    }

    return 0;
}
