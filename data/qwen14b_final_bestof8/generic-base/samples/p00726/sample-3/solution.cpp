#include <iostream>
#include <string>
#include <stack>
#include <vector>

using namespace std;

struct Node {
    int repeat;
    string content;
};

string expand(const string& s) {
    stack<Node> stk;
    string result;
    int num = 0;
    
    for (char ch : s) {
        if (isdigit(ch)) {
            num = num * 10 + (ch - '0');
        } else if (ch == '(') {
            stk.push({num, ""});
            num = 0;
        } else if (ch == ')') {
            Node node = stk.top();
            stk.pop();
            string expanded = expand(node.content);
            for (int i = 0; i < node.repeat; ++i) {
                result += expanded;
            }
        } else {
            if (!stk.empty()) {
                stk.top().content += ch;
            } else {
                result += ch;
            }
        }
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) break;
        
        string expanded = expand(s);
        if (i < expanded.size()) {
            cout << expanded[i] << '\n';
        } else {
            cout << '0' << '\n';
        }
    }
    return 0;
}
