#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPayAllAmounts(const vector<int>& coins) {
    int maxAmount = 1000; // We assume we need to check up to 1000 for practical purposes
    vector<bool> canPay(maxAmount + 1, false);
    canPay[0] = true;

    for (int i = 1; i <= maxAmount; ++i) {
        for (int coin : coins) {
            if (i >= coin && canPay[i - coin]) {
                canPay[i] = true;
                break;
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

bool greedyAlgorithmWorks(const vector<int>& coins) {
    int maxAmount = 1000; // We assume we need to check up to 1000 for practical purposes
    for (int amount = 1; amount <= maxAmount; ++amount) {
        int originalCoins = amount;
        int greedyCoins = amount;
        int tempAmount = amount;

        // Try to use the largest coin first
        for (auto it = coins.rbegin(); it != coins.rend(); ++it) {
            while (tempAmount >= *it) {
                tempAmount -= *it;
                greedyCoins -= *it;
            }
        }

        // Check if greedy algorithm uses more coins than necessary
        if (originalCoins > greedyCoins) {
            return false;
        }
    }

    return true;
}

int main() {
    int testCase = 1;
    int n;
    while (cin >> n && n != 0) {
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
