#include <iostream>
#include <string>
#include <stack>
#include <sstream>

using namespace std;

char getCharAt(const string& s, int i) {
    stack<pair<int, int>> st;
    int len = 0;
    stringstream ss(s);
    char ch;
    while (ss >> ch) {
        if (isdigit(ch)) {
            ss.putback(ch);
            int repeat;
            ss >> repeat;
            if (!st.empty() && st.top().second == len) {
                st.pop();
            }
            st.push({repeat, len});
            len *= repeat;
        } else {
            if (!st.empty()) {
                st.top().second++;
            }
            len++;
            if (len - 1 == i) {
                return ch;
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
        cout << getCharAt(s, i) << endl;
    }
    return 0;
}
