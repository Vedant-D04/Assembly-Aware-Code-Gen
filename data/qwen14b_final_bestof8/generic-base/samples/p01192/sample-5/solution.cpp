#include <iostream>
#include <vector>
#include <algorithm>

bool canPayAll(std::vector<int> &coins) {
    int maxCoin = coins.back();
    std::vector<bool> canPay(maxCoin + 1);
    canPay[0] = true;
    
    for (int coin : coins) {
        for (int j = maxCoin; j >= coin; --j) {
            if (canPay[j - coin]) {
                canPay[j] = true;
            }
        }
    }
    
    for (int i = 1; i <= maxCoin; ++i) {
        if (!canPay[i]) {
            return false;
        }
    }
    
    return true;
}

bool canUseGreedy(std::vector<int> &coins) {
    for (int i = 1; i < coins.size(); ++i) {
        if (coins[i] % coins[i - 1] != 0) {
            return false;
        }
    }
    return true;
}

int main() {
    int testCase = 0;
    while (true) {
        int n;
        std::cin >> n;
        if (n == 0) break;
        
        std::vector<int> coins(n);
        for (int &coin : coins) {
            std::cin >> coin;
        }
        
        std::cout << "Case #" << ++testCase << ": ";
        if (!canPayAll(coins)) {
            std::cout << "Cannot pay some amount\n";
        } else if (!canUseGreedy(coins)) {
            std::cout << "Cannot use greedy algorithm\n";
        } else {
            std::cout << "OK\n";
        }
    }
    return 0;
}
