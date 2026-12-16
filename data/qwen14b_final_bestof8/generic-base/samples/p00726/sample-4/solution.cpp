#include <iostream>
#include <string>
#include <stack>

using namespace std;

char getCharAtPosition(const string& s, int pos) {
    stack<pair<int, int>> st; // {count, index}
    int len = 0;
    
    for (int i = 0; i < s.size(); ++i) {
        if (isdigit(s[i])) {
            int num = 0;
            while (isdigit(s[i])) {
                num = num * 10 + (s[i] - '0');
                ++i;
            }
            --i; // Adjust for the extra increment in the loop
            st.push({num, len});
        } else if (s[i] == ')') {
            auto [num, start] = st.top();
            st.pop();
            int innerLen = len - start;
            if (pos >= start && pos < start + num * innerLen) {
                return getCharAtPosition(s.substr(start + 1, innerLen - 2), pos - start);
            }
            len = start;
        } else {
            if (pos == len) {
                return s[i];
            }
            ++len;
        }
    }
    return '0'; // If position is out of bounds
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
