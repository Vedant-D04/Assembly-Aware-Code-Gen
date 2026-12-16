#include <iostream>
#include <vector>
#include <algorithm>

bool canPayAllAmounts(const std::vector<int>& coins) {
    // Check if we can form all amounts from 1 to 999 using the given coins
    std::vector<bool> dp(1000, false);
    dp[0] = true;
    
    for (int coin : coins) {
        for (int i = 999; i >= coin; --i) {
            dp[i] = dp[i] || dp[i - coin];
        }
    }
    
    return std::all_of(dp.begin() + 1, dp.end(), [](bool x) { return x; });
}

bool canUseGreedyAlgorithm(const std::vector<int>& coins) {
    // Check if the greedy algorithm works for all amounts
    for (int amount = 1; amount <= 999; ++amount) {
        int count = 0;
        int remaining = amount;
        
        for (int i = coins.size() - 1; i >= 0 && remaining > 0; --i) {
            count += remaining / coins[i];
            remaining %= coins[i];
        }
        
        if (remaining != 0) {
            return false;
        }
        
        // Now check if there's a better way to make the same amount
        for (int i = coins.size() - 1; i >= 0; --i) {
            if (count == 0) break;
            if (remaining + coins[i] <= amount) {
                int newRemaining = remaining + coins[i];
                int newCount = count - 1;
                
                for (int j = i - 1; j >= 0 && newRemaining > 0; --j) {
                    newCount += newRemaining / coins[j];
                    newRemaining %= coins[j];
                }
                
                if (newRemaining == 0 && newCount < count) {
                    return false;
                }
            }
        }
    }
    
    return true;
}

int main() {
    int testCaseNumber = 1;
    
    while (true) {
        int n;
        std::cin >> n;
        if (n == 0) break;
        
        std::vector<int> coins(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> coins[i];
        }
        
        bool canPay = canPayAllAmounts(coins);
        bool canUseGreedy = canUseGreedyAlgorithm(coins);
        
        std::cout << "Case #" << testCaseNumber << ": ";
        if (!canPay) {
            std::cout << "Cannot pay some amount";
        } else if (!canUseGreedy) {
            std::cout << "Cannot use greedy algorithm";
        } else {
            std::cout << "OK";
        }
        std::cout << std::endl;
        
        ++testCaseNumber;
    }
    
    return 0;
}
