#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 100005;
int dp[MAXN][2];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string s;
    while (cin >> s && s != "#") {
        int n = s.size();
        fill(dp[0], dp[n], -1);
        dp[0][0] = dp[0][1] = 0;
        
        for (int i = 1; i < n; ++i) {
            int dir = s[i] - '0';
            for (int j = 0; j < 2; ++j) {
                if (dp[i-1][j] == -1) continue;
                
                // Check if the current direction can be reached from the previous one
                bool valid = true;
                switch (dir) {
                    case 1: case 3: case 7: case 9:
                        if (s[i-1] == '1' || s[i-1] == '3' || s[i-1] == '7' || s[i-1] == '9') valid = false;
                        break;
                    case 2: case 4: case 6: case 8:
                        if (s[i-1] == '2' || s[i-1] == '4' || s[i-1] == '6' || s[i-1] == '8') valid = false;
                        break;
                    case 5:
                        valid = false;
                        break;
                }
                
                if (valid) {
                    dp[i][j] = min(dp[i][j], dp[i-1][j]);
                } else {
                    dp[i][j] = min(dp[i][j], dp[i-1][j^1] + 1);
                }
            }
        }
        
        cout << min(dp[n-1][0], dp[n-1][1]) << '\n';
    }
    
    return 0;
}
