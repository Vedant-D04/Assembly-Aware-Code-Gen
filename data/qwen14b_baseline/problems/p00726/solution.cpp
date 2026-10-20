#include <iostream>
#include <string>
#include <stack>
#include <vector>

using namespace std;

string expand(const string& s) {
    stack<pair<int, int>> st; // {count, start}
    string result;
    int n = s.size();
    
    for (int i = 0; i < n; ++i) {
        if (isdigit(s[i])) {
            int count = 0;
            while (i < n && isdigit(s[i])) {
                count = count * 10 + (s[i] - '0');
                ++i;
            }
            --i; // Adjust for the extra increment in the loop
            st.push({count, result.size()});
        } else if (s[i] == '(') {
            st.push({-1, result.size()});
        } else if (s[i] == ')') {
            string sub = result.substr(st.top().second);
            result.resize(st.top().second);
            st.pop();
            int repeat = st.top().first;
            st.pop();
            for (int j = 0; j < repeat; ++j) {
                result += sub;
            }
        } else {
            result += s[i];
        }
    }
    return result;
}

char findIthLetter(const string& s, int i) {
    string expanded = expand(s);
    if (i >= expanded.size()) {
        return '0';
    }
    return expanded[i];
}

int main() {
    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) {
            break;
        }
        cout << findIthLetter(s, i) << endl;
    }
    return 0;
}
