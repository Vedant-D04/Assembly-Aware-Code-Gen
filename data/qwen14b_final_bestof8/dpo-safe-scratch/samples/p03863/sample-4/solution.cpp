#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string s;
    cin >> s;
    
    int n = s.size();
    
    // Precompute Grundy numbers for substrings of length 3
    vector<int> grundy(1 << 3, 0);
    for (int i = 0; i < 8; ++i) {
        string t = "";
        for (int j = 0; j < 3; ++j) {
            if (i & (1 << j)) {
                t += "a";
            } else {
                t += "b";
            }
        }
        if (t[0] != t[1] && t[1] != t[2]) {
            grundy[i] = 1; // Non-zero Grundy number means a win for the first player
        }
    }
    
    // Compute Grundy numbers for longer substrings
    vector<int> dp(n + 1, 0);
    for (int len = 4; len <= n; ++len) {
        for (int i = 0; i <= n - len; ++i) {
            string t = s.substr(i, len);
            dp[len] |= !(grundy[(t[0] == 'a') << 2 | (t[1] == 'a') << 1 | (t[2] == 'a')]);
        }
    }
    
    // Determine the winner
    if (dp[n]) {
        cout << "First" << endl;
    } else {
        cout << "Second" << endl;
    }
    
    return 0;
}
