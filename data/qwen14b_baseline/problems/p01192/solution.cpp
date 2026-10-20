#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPayAllAmounts(const vector<int>& coins) {
    int maxAmount = 1000; // We only need to check up to 1000 as per the problem constraints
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

    return all_of(canPay.begin() + 1, canPay.end(), [](bool x) { return x; });
}

bool greedyAlgorithmWorks(const vector<int>& coins) {
    for (int amount = 1; amount <= 1000; ++amount) {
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

        vector<int> optimalCoins;
        remaining = amount;

        for (int i = 0; i < coins.size(); ++i) {
            while (remaining >= coins[i]) {
                optimalCoins.push_back(coins[i]);
                remaining -= coins[i];
            }
        }

        if (usedCoins.size() > optimalCoins.size()) {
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
