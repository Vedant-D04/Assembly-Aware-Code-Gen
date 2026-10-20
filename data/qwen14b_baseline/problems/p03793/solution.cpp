#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool processString(const string& t) {
    int n = t.size();
    vector<int> stack;
    
    for (int i = 0; i < n; ++i) {
        if (!stack.empty() && t[stack.back()] == t[i]) {
            char nextChar = t[stack.back()] + 1;
            if (nextChar > 'z') {
                stack.pop_back();
            } else {
                stack.pop_back();
                stack.push_back(nextChar);
            }
        } else {
            stack.push_back(t[i]);
        }
    }
    
    return stack.empty();
}

int main() {
    string s;
    cin >> s;
    int Q;
    cin >> Q;
    
    while (Q--) {
        int l, r;
        cin >> l >> r;
        string sub = s.substr(l - 1, r - l + 1);
        if (processString(sub)) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }
    
    return 0;
}
