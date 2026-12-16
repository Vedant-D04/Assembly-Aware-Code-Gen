#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPayAllAmounts(const vector<int>& coins) {
    int maxAmount = 1000; // We assume we need to check up to 1000 units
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

bool greedyAlgorithmWorks(const vector<int>& coins) {
    int maxAmount = 1000; // We assume we need to check up to 1000 units
    for (int amount = 1; amount <= maxAmount; ++amount) {
        vector<int> usedCoins;
        int remaining = amount;
        for (int i = coins.size() - 1; i >= 0; --i) {
            while (remaining >= coins[i]) {
                usedCoins.push_back(coins[i]);
                remaining -= coins[i];
            }
        }
        if (remaining != 0) {
            continue;
        }

        // Check if there's a better solution
        for (int i = 0; i < usedCoins.size(); ++i) {
            for (int j = i + 1; j < usedCoins.size(); ++j) {
                if (usedCoins[i] > usedCoins[j]) {
                    swap(usedCoins[i], usedCoins[j]);
                    remaining = amount;
                    for (int k = 0; k < usedCoins.size(); ++k) {
                        while (remaining >= usedCoins[k]) {
                            usedCoins[k] += usedCoins[k];
                            remaining -= usedCoins[k];
                        }
                    }
                    if (remaining == 0) {
                        return false;
                    }
                    swap(usedCoins[i], usedCoins[j]);
                }
            }
        }
    }
    return true;
}

int main() {
    int testCase = 1;
    while (true) {
        int n;
        cin >> n;
        if (n == 0) {
            break;
        }
        vector<int> coins(n);
        for (int i = 0; i < n; ++i) {
            cin >> coins[i];
        }

        cout << "Case #" << testCase << ": ";
        if (!canPayAllAmounts(coins)) {
            cout << "Cannot pay some amount" << endl;
        } else if (!greedyAlgorithmWorks(coins)) {
            cout << "Cannot use greedy algorithm" << endl;
        } else {
            cout << "OK" << endl;
        }
        ++testCase;
    }
    return 0;
}
