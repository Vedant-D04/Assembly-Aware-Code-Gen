#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

using namespace std;

int minSubstitutions(const vector<pair<string, string>>& subs, const string& gamma, const string& delta) {
    int n = gamma.size();
    int m = delta.size();
    
    // Create a DP table where dp[i][j] represents the minimum number of substitutions
    // needed to transform gamma[0:i] into delta[0:j]
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));
    
    // Base case: transforming an empty gamma into an empty delta requires 0 substitutions
    dp[0][0] = 0;
    
    // Fill the DP table
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= m; ++j) {
            if (i > 0 && dp[i - 1][j] != -1) {
                // Option 1: Do not use any substitution
                dp[i][j] = dp[i - 1][j];
            }
            
            for (const auto& [alpha, beta] : subs) {
                int len_alpha = alpha.size();
                int len_beta = beta.size();
                
                if (i >= len_alpha && j >= len_beta && gamma.substr(i - len_alpha, len_alpha) == alpha) {
                    if (dp[i - len_alpha][j - len_beta] != -1) {
                        int new_cost = dp[i - len_alpha][j - len_beta] + 1;
                        if (dp[i][j] == -1 || new_cost < dp[i][j]) {
                            dp[i][j] = new_cost;
                        }
                    }
                }
            }
        }
    }
    
    return dp[n][m];
}

int main() {
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;
        
        vector<pair<string, string>> subs(n);
        for (int i = 0; i < n; ++i) {
            cin >> subs[i].first >> subs[i].second;
        }
        
        string gamma, delta;
        cin >> gamma >> delta;
        
        int result = minSubstitutions(subs, gamma, delta);
        cout << result << endl;
    }
    
    return 0;
}
