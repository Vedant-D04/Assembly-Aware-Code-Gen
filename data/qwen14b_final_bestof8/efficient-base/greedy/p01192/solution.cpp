#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPayAllAmounts(const vector<int>& coins) {
    int maxAmount = 1000;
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
    int maxAmount = 1000;
    vector<int> minCoins(maxAmount + 1, 1001);
    minCoins[0] = 0;

    for (int amount = 1; amount <= maxAmount; ++amount) {
        for (int coin : coins) {
            if (amount >= coin && minCoins[amount - coin] + 1 < minCoins[amount]) {
                minCoins[amount] = minCoins[amount - coin] + 1;
            }
        }
    }

    for (int amount = 1; amount <= maxAmount; ++amount) {
        int greedyCount = 0;
        int remaining = amount;
        for (int i = coins.size() - 1; i >= 0 && remaining > 0; --i) {
            greedyCount += remaining / coins[i];
            remaining %= coins[i];
        }
        if (greedyCount != minCoins[amount]) {
            return false;
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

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
        } else if (!canUseGreedyAlgorithm(coins)) {
            cout << "Cannot use greedy algorithm\n";
        } else {
            cout << "OK\n";
        }

        ++testCase;
    }

    return 0;
}
