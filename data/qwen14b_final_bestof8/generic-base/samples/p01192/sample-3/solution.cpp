#include <iostream>
#include <vector>
#include <algorithm>

bool canPayAllAmounts(const std::vector<int>& coins) {
    bool dp[1001] = {true};
    for (int i = 1; i <= 1000; ++i) {
        for (int c : coins) {
            if (i >= c && dp[i - c]) {
                dp[i] = true;
                break;
            }
        }
    }
    for (int i = 1; i <= 1000; ++i) {
        if (!dp[i]) return false;
    }
    return true;
}

bool canUseGreedyAlgorithm(const std::vector<int>& coins) {
    for (int i = 2; i < coins.size(); ++i) {
        if (coins[i] > 2 * coins[i - 1] + coins[i - 2]) {
            return false;
        }
    }
    return true;
}

int main() {
    int caseNumber = 0;
    while (true) {
        int n;
        std::cin >> n;
        if (n == 0) break;
        ++caseNumber;
        std::vector<int> coins(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> coins[i];
        }
        
        if (!canPayAllAmounts(coins)) {
            std::cout << "Case #" << caseNumber << ": Cannot pay some amount\n";
        } else if (!canUseGreedyAlgorithm(coins)) {
            std::cout << "Case #" << caseNumber << ": Cannot use greedy algorithm\n";
        } else {
            std::cout << "Case #" << caseNumber << ": OK\n";
        }
    }
    return 0;
}
