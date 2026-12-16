#include <iostream>
#include <string>
#include <stack>
#include <vector>

using namespace std;

string decompress(const string& s) {
    stack<pair<int, int>> st; // {index, repeat}
    string result;
    int n = s.size();
    
    for (int i = 0; i < n; ++i) {
        if (isdigit(s[i])) {
            int num = 0;
            while (i < n && isdigit(s[i])) {
                num = num * 10 + (s[i] - '0');
                ++i;
            }
            --i; // Adjust for the extra increment in the loop
            st.push({result.size(), num});
        } else if (s[i] == '(') {
            continue;
        } else if (s[i] == ')') {
            auto [start, repeat] = st.top();
            st.pop();
            string sub = result.substr(start);
            result.resize(start);
            for (int j = 0; j < repeat; ++j) {
                result += sub;
            }
        } else {
            result += s[i];
        }
    }
    
    return result;
}

int main() {
    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) break;
        string decompressed = decompress(s);
        if (i >= decompressed.size()) {
            cout << "0\n";
        } else {
            cout << decompressed[i] << "\n";
        }
    }
    return 0;
}
