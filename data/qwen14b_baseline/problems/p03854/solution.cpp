#include <iostream>
#include <string>
using namespace std;

bool canFormString(const string& s) {
    int n = s.size();
    string patterns[] = {"dream", "dreamer", "erase", "eraser"};
    
    // Create a DP array where dp[i] is true if s[0...i] can be formed
    bool dp[n + 1];
    fill(dp, dp + n + 1, false);
    dp[0] = true; // Base case: empty string can always be formed
    
    for (int i = 1; i <= n; ++i) {
        for (const string& pattern : patterns) {
            int len = pattern.size();
            if (i >= len && dp[i - len] && s.substr(i - len, len) == pattern) {
                dp[i] = true;
                break;
            }
        }
    }
    
    return dp[n];
}

int main() {
    string s;
    cin >> s;
    if (canFormString(s)) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
    return 0;
}
