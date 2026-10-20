#include <climits>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int case_number = 0;
    while (true) {
        int n, w;
        cin >> n >> w;
        if (n == 0 && w == 0) break;
        
        vector<int> words(n);
        for (int i = 0; i < n; ++i) {
            cin >> words[i];
        }
        
        vector<int> dp(n + 1, INT_MAX);
        dp[n] = 0;
        
        for (int i = n - 1; i >= 0; --i) {
            int sum = 0;
            for (int j = i; j < n; ++j) {
                sum += words[j];
                if (sum > w) break;
                int cost = j == n - 1 ? max(0, w - sum) : abs(w - sum);
                dp[i] = min(dp[i], cost + dp[j + 1]);
            }
        }
        
        cout << "Case " << ++case_number << ": " << dp[0] << endl;
    }
    
    return 0;
}
