#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPayAllAmounts(const vector<int>& coins) {
    int maxCoin = coins.back();
    vector<bool> canPay(maxCoin + 1, false);
    canPay[0] = true;
    
    for (int amount = 1; amount <= maxCoin; ++amount) {
        for (int coin : coins) {
            if (amount >= coin && canPay[amount - coin]) {
                canPay[amount] = true;
                break;
            }
        }
    }
    
    for (int amount = 1; amount <= maxCoin; ++amount) {
        if (!canPay[amount]) {
            return false;
        }
    }
    
    return true;
}

bool greedyAlgorithmWorks(const vector<int>& coins) {
    int maxCoin = coins.back();
    vector<bool> canPayWithFewerCoins(maxCoin + 1, false);
    canPayWithFewerCoins[0] = true;
    
    for (int amount = 1; amount <= maxCoin; ++amount) {
        int minCoins = amount;
        for (int coin : coins) {
            if (amount >= coin && canPayWithFewerCoins[amount - coin]) {
                minCoins = min(minCoins, 1 + canPayWithFewerCoins[amount - coin]);
            }
        }
        canPayWithFewerCoins[amount] = minCoins;
    }
    
    for (int amount = 1; amount <= maxCoin; ++amount) {
        int greedyCoins = 0;
        for (auto it = coins.rbegin(); it != coins.rend(); ++it) {
            while (amount >= *it) {
                amount -= *it;
                ++greedyCoins;
            }
        }
        if (greedyCoins > canPayWithFewerCoins[maxCoin]) {
            return false;
        }
    }
    
    return true;
}

int main() {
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
        } else if (!greedyAlgorithmWorks(coins)) {
            cout << "Cannot use greedy algorithm\n";
        } else {
            cout << "OK\n";
        }
        
        ++testCase;
    }
    
    return 0;
}
