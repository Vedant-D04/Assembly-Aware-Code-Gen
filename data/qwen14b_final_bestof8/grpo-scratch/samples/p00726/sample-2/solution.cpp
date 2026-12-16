#include <iostream>
#include <string>
#include <stack>
#include <vector>

using namespace std;

string decompress(const string& s) {
    stack<pair<int, string>> st;
    string current = "";
    int num = 0;
    for (char c : s) {
        if (isdigit(c)) {
            num = num * 10 + (c - '0');
        } else if (c == '(') {
            st.push({num, current});
            current = "";
            num = 0;
        } else if (c == ')') {
            string repeated = current;
            for (int i = 1; i < st.top().first; ++i) {
                repeated += current;
            }
            current = st.top().second + repeated;
            st.pop();
        } else {
            current += c;
        }
    }
    return current;
}

char findIthLetter(const string& s, int i) {
    string decompressed = decompress(s);
    if (i >= decompressed.length()) {
        return '0';
    }
    return decompressed[i];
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
