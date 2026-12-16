#include <iostream>
#include <vector>
#include <algorithm>

bool canPayAllAmounts(const std::vector<int>& coins) {
    int maxAmount = 1000; // Since the maximum coin value is less than 1000
    std::vector<bool> canPay(maxAmount + 1, false);
    canPay[0] = true;
    
    for (int i = 0; i < coins.size(); ++i) {
        for (int j = coins[i]; j <= maxAmount; ++j) {
            if (canPay[j - coins[i]]) {
                canPay[j] = true;
            }
        }
    }
    
    for (int i = 1; i <= maxAmount; ++i) {
        if (!canPay[i]) {
            return false;
        }
    }
    
    return true;
}

bool canUseGreedyAlgorithm(const std::vector<int>& coins) {
    for (int i = 1; i < coins.size(); ++i) {
        if (coins[i] % coins[i - 1] != 0) {
            return false;
        }
    }
    return true;
}

int main() {
    int testCase = 1;
    while (true) {
        int n;
        std::cin >> n;
        if (n == 0) break;
        
        std::vector<int> coins(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> coins[i];
        }
        
        if (!canPayAllAmounts(coins)) {
            std::cout << "Case #" << testCase << ": Cannot pay some amount\n";
        } else if (!canUseGreedyAlgorithm(coins)) {
            std::cout << "Case #" << testCase << ": Cannot use greedy algorithm\n";
        } else {
            std::cout << "Case #" << testCase << ": OK\n";
        }
        
        ++testCase;
    }
    
    return 0;
}
