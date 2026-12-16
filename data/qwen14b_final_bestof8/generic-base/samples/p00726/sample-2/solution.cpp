#include <iostream>
#include <string>
#include <stack>

using namespace std;

char getCharAtPosition(const string& s, int pos) {
    stack<pair<int, int>> st;
    int len = 0;
    int n = s.size();
    
    for (int i = 0; i < n; ++i) {
        if (isdigit(s[i])) {
            int num = 0;
            while (i < n && isdigit(s[i])) {
                num = num * 10 + (s[i] - '0');
                ++i;
            }
            --i;
            st.push({len, num});
        } else if (s[i] == '(') {
            continue;
        } else if (s[i] == ')') {
            auto [startLen, repeat] = st.top();
            st.pop();
            int subLen = len - startLen;
            if (pos >= startLen && pos < startLen + subLen * repeat) {
                int offset = (pos - startLen) % subLen;
                return getCharAtPosition(s, startLen + offset);
            }
        } else {
            if (pos == len) {
                return s[i];
            }
            ++len;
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
