#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
    int m;
    cin >> m;
    
    while (m--) {
        string train;
        cin >> train;
        
        int n = train.size();
        vector<int> dp(n + 1, 0);
        dp[0] = 1;
        
        for (int i = 1; i <= n; ++i) {
            unordered_map<char, int> count;
            for (int j = i - 1; j >= 0; --j) {
                count[train[j]]++;
                dp[i] += dp[j];
            }
            for (auto& [c, cnt] : count) {
                dp[i] -= dp[i - cnt];
            }
        }
        
        cout << dp[n] << endl;
    }
    
    return 0;
}
