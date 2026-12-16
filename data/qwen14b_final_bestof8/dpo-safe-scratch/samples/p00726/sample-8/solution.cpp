#include <iostream>
#include <string>
#include <stack>
using namespace std;

string expand(const string &s) {
    stack<pair<int, int>> st;
    string result = "";
    for (int i = 0; i < s.length(); ++i) {
        if (isdigit(s[i])) {
            int num = 0;
            while (i < s.length() && isdigit(s[i])) {
                num = num * 10 + (s[i] - '0');
                i++;
            }
            i--;
            st.push({num, result.length()});
        } else if (s[i] == '(') {
            st.push({-1, result.length()});
        } else if (s[i] == ')') {
            auto [count, start] = st.top();
            st.pop();
            string sub = result.substr(start);
            if (st.top().first != -1) {
                sub = expand(sub);
            }
            string repeated = "";
            for (int j = 0; j < count; ++j) {
                repeated += sub;
            }
            result.erase(result.begin() + start);
            result.insert(start, repeated);
        } else {
            result += s[i];
        }
    }
    return result;
}

int main() {
    string s;
    int i;
    while (cin >> s >> i && !(s == "0" && i == 0)) {
        string expanded = expand(s);
        if (i >= expanded.length()) {
            cout << "0" << endl;
        } else {
            cout << expanded[i] << endl;
        }
    }
    return 0;
}
