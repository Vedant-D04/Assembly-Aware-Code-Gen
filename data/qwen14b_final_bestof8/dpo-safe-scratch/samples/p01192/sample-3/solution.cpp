#include <iostream>
#include <vector>
#include <algorithm>

bool canPayAllAmounts(const std::vector<int>& coins) {
    // Check if we can make all amounts from 1 to max(coins)
    int maxCoin = coins.back();
    std::vector<bool> dp(maxCoin + 1, false);
    dp[0] = true;

    for (int coin : coins) {
        for (int i = coin; i <= maxCoin; ++i) {
            dp[i] = dp[i] || dp[i - coin];
        }
    }

    return std::all_of(dp.begin() + 1, dp.end(), [](bool v) { return v; });
}

bool greedyIsOptimal(const std::vector<int>& coins) {
    // Check if greedy algorithm works optimally
    for (int amount = 1; amount <= 1000; ++amount) {
        std::vector<int> usedCoins;
        int remaining = amount;
        for (int i = coins.size() - 1; i >= 0 && remaining > 0; --i) {
            while (remaining >= coins[i]) {
                usedCoins.push_back(coins[i]);
                remaining -= coins[i];
            }
        }

        if (remaining != 0) {
            continue; // This amount cannot be paid, skip
        }

        // Try to find a better solution
        for (int i = 0; i < usedCoins.size(); ++i) {
            for (int j = i + 1; j < usedCoins.size(); ++j) {
                if (usedCoins[i] > usedCoins[j] && usedCoins[i] % usedCoins[j] == 0) {
                    // Swap and check if it's still valid
                    std::swap(usedCoins[i], usedCoins[j]);
                    int newRemaining = amount;
                    for (int k = usedCoins.size() - 1; k >= 0 && newRemaining > 0; --k) {
                        while (newRemaining >= usedCoins[k]) {
                            newRemaining -= usedCoins[k];
                        }
                    }
                    if (newRemaining == 0) {
                        return false; // Found a better solution
                    }
                    std::swap(usedCoins[i], usedCoins[j]); // Swap back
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
        for (int& coin : coins) {
            std::cin >> coin;
        }
        
        std::cout << "Case #" << testCaseNumber << ": ";
        if (!canPayAllAmounts(coins)) {
            std::cout << "Cannot pay some amount\n";
        } else if (!greedyIsOptimal(coins)) {
            std::cout << "Cannot use greedy algorithm\n";
        } else {
            std::cout << "OK\n";
        }
        
        ++testCaseNumber;
    }
    
    return 0;
}
