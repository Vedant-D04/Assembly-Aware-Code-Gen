#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPayAllAmounts(const vector<int>& coins) {
    int maxCoin = *max_element(coins.begin(), coins.end());
    vector<bool> canPay(maxCoin + 1, false);
    canPay[0] = true;

    for (int coin : coins) {
        for (int i = maxCoin; i >= coin; --i) {
            if (canPay[i - coin]) {
                canPay[i] = true;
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

bool greedyIsOptimal(const vector<int>& coins) {
    for (int amount = 1; amount <= 1000; ++amount) {
        vector<int> greedyCoins;
        int remaining = amount;

        for (int i = coins.size() - 1; i >= 0 && remaining > 0; --i) {
            while (remaining >= coins[i]) {
                greedyCoins.push_back(coins[i]);
                remaining -= coins[i];
            }
        }

        vector<int> optimalCoins = greedyCoins;
        sort(optimalCoins.begin(), optimalCoins.end(), greater<int>());
        do {
            int sum = 0;
            for (int coin : optimalCoins) {
                sum += coin;
            }
            if (sum == amount && optimalCoins.size() < greedyCoins.size()) {
                return false;
            }
        } while (next_permutation(optimalCoins.begin(), optimalCoins.end()));

        greedyCoins.clear();
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int testCase = 1;
    int n;
    while (cin >> n && n != 0) {
        vector<int> coins(n);
        for (int& coin : coins) {
            cin >> coin;
        }

        cout << "Case #" << testCase << ": ";
        if (!canPayAllAmounts(coins)) {
            cout << "Cannot pay some amount\n";
        } else if (!greedyIsOptimal(coins)) {
            cout << "Cannot use greedy algorithm\n";
        } else {
            cout << "OK\n";
        }
        ++testCase;
    }

    return 0;
}
