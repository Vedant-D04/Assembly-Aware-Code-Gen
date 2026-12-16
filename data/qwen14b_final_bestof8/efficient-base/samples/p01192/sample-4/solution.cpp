#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPayAllAmounts(const vector<int>& coins) {
    int maxAmount = 1000;
    vector<bool> dp(maxAmount + 1, false);
    dp[0] = true;
    
    for (int coin : coins) {
        for (int i = coin; i <= maxAmount; ++i) {
            dp[i] |= dp[i - coin];
        }
    }
    
    for (int i = 1; i <= maxAmount; ++i) {
        if (!dp[i]) {
            return false;
        }
    }
    return true;
}

bool canUseGreedyAlgorithm(const vector<int>& coins) {
    int maxAmount = 1000;
    vector<int> dp(maxAmount + 1, 1001);
    dp[0] = 0;
    
    for (int i = 1; i <= maxAmount; ++i) {
        for (int coin : coins) {
            if (i >= coin && dp[i - coin] + 1 < dp[i]) {
                dp[i] = dp[i - coin] + 1;
            }
        }
    }
    
    for (int i = 1; i <= maxAmount; ++i) {
        for (int coin : coins) {
            if (i >= coin && dp[i] > dp[i - coin] + 1) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int testCase = 1;
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;
        
        vector<int> coins(n);
        for (int i = 0; i < n; ++i) {
            cin >> coins[i];
        }
        
        cout << "Case #" << testCase << ": ";
        if (!canPayAllAmounts(coins)) {
            cout << "Cannot pay some amount\n";
        } else if (!canUseGreedyAlgorithm(coins)) {
            cout << "Cannot use greedy algorithm\n";
        } else {
            cout << "OK\n";
        }
        ++testCase;
    }
    return 0;
}
