#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPayAllAmounts(const vector<int>& coins) {
    int maxAmount = 1000; // We assume we need to check up to 1000 for practical purposes
    vector<bool> canPay(maxAmount + 1, false);
    canPay[0] = true;
    
    for (int amount = 1; amount <= maxAmount; ++amount) {
        for (int coin : coins) {
            if (amount >= coin && canPay[amount - coin]) {
                canPay[amount] = true;
                break;
            }
        }
    }
    
    for (int amount = 1; amount <= maxAmount; ++amount) {
        if (!canPay[amount]) {
            return false;
        }
    }
    
    return true;
}

bool canUseGreedyAlgorithm(const vector<int>& coins) {
    int maxAmount = 1000; // We assume we need to check up to 1000 for practical purposes
    for (int amount = 1; amount <= maxAmount; ++amount) {
        int remaining = amount;
        bool usedGreedy = true;
        
        for (auto it = coins.rbegin(); it != coins.rend() && remaining > 0; ++it) {
            int coin = *it;
            while (remaining >= coin) {
                remaining -= coin;
            }
        }
        
        if (remaining == 0) {
            continue;
        }
        
        int minCoins = INT_MAX;
        vector<int> dp(maxAmount + 1, INT_MAX);
        dp[0] = 0;
        
        for (int i = 0; i < coins.size(); ++i) {
            for (int j = coins[i]; j <= maxAmount; ++j) {
                if (dp[j - coins[i]] != INT_MAX) {
                    dp[j] = min(dp[j], dp[j - coins[i]] + 1);
                }
            }
        }
        
        if (dp[amount] != INT_MAX && dp[amount] < usedGreedy) {
            return false;
        }
    }
    
    return true;
}

int main() {
    int testCaseNumber = 0;
    while (true) {
        int n;
        cin >> n;
        if (n == 0) {
            break;
        }
        
        ++testCaseNumber;
        vector<int> coins(n);
        for (int i = 0; i < n; ++i) {
            cin >> coins[i];
        }
        
        cout << "Case #" << testCaseNumber << ": ";
        if (!canPayAllAmounts(coins)) {
            cout << "Cannot pay some amount" << endl;
        } else if (!canUseGreedyAlgorithm(coins)) {
            cout << "Cannot use greedy algorithm" << endl;
        } else {
            cout << "OK" << endl;
        }
    }
    
    return 0;
}
