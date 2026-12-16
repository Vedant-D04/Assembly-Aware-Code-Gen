#include <iostream>
#include <string>
#include <vector>
#include <stack>

using namespace std;

// Function to evaluate the expression and get the i-th character
char getIthCharacter(const string& s, int i) {
    stack<pair<string, int>> st;
    int len = 0;
    int j = 0;

    while (j < s.length()) {
        if (isdigit(s[j])) {
            int num = 0;
            while (isdigit(s[j])) {
                num = num * 10 + (s[j] - '0');
                j++;
            }
            if (s[j] == '(') {
                int start = j + 1;
                int balance = 1;
                j++;
                while (balance != 0) {
                    if (s[j] == '(') balance++;
                    else if (s[j] == ')') balance--;
                    j++;
                }
                j--; // To account for the last increment
                st.push({s.substr(start, j - start), num});
            } else {
                st.push({string(1, s[j]), num});
                j++;
            }
        } else {
            st.push({string(1, s[j]), 1});
            j++;
        }
    }

    while (!st.empty()) {
        auto [seq, count] = st.top();
        st.pop();

        if (len + seq.length() * count > i) {
            int pos = i - len;
            if (pos >= seq.length() * count) {
                return '0';
            }
            return seq[pos % seq.length()];
        }
        len += seq.length() * count;
    }

    return '0';
}

int main() {
    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) break;
        cout << getIthCharacter(s, i) << endl;
    }
    return 0;
}
