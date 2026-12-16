#include <iostream>
#include <string>
#include <stack>
#include <vector>

using namespace std;

char getCharAtPosition(const string& s, int pos) {
    stack<pair<int, int>> st;
    int len = 0;
    int i = 0;
    
    while (i < s.size()) {
        if (isdigit(s[i])) {
            int num = 0;
            while (i < s.size() && isdigit(s[i])) {
                num = num * 10 + (s[i] - '0');
                ++i;
            }
            --i;
            st.push({num, len});
        } else if (s[i] == '(') {
            st.push({-1, len});
        } else if (s[i] == ')') {
            auto [num, start] = st.top();
            st.pop();
            if (st.top().first != -1) {
                num *= st.top().first;
                st.pop();
            }
            st.push({num, start});
        } else {
            if (len == pos) {
                return s[i];
            }
            ++len;
        }
        ++i;
    }
    
    while (!st.empty()) {
        auto [num, start] = st.top();
        st.pop();
        if (pos >= start && pos < start + num * (st.empty() ? 1 : st.top().first)) {
            if (st.empty()) {
                return getCharAtPosition(s, pos - start);
            } else {
                return getCharAtPosition(s, (pos - start) / st.top().first + start);
            }
        }
    }
    
    return '0';
}

int main() {
    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) break;
        cout << getCharAtPosition(s, i) << endl;
    }
    return 0;
}
