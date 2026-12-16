#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, t;
    cin >> s >> t;
    
    // If t is longer than s * 100, it can't be a subsequence
    if (t.size() > 100 * s.size()) {
        cout << "-1" << endl;
        return 0;
    }
    
    // Try to find t as a subsequence in the concatenated string
    int pos = 0;
    for (int i = 0; i < t.size(); ++i) {
        bool found = false;
        while (pos < s.size()) {
            if (s[pos] == t[i]) {
                found = true;
                break;
            }
            pos++;
        }
        if (!found) {
            cout << "-1" << endl;
            return 0;
        }
        pos++; // Move to the next character in s
    }
    
    // Calculate the minimum i
    int min_i = (pos + s.size() - 1) / s.size();
    cout << min_i << endl;
    return 0;
}
