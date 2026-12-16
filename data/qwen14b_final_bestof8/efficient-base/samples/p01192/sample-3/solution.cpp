#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPayAllAmounts(const vector<int>& coins) {
    int maxAmount = 1000;
    bool canPay[maxAmount + 1] = {false};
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

bool canUseGreedyAlgorithm(const vector<int>& coins) {
    for (int i = 1; i < coins.size(); ++i) {
        if (coins[i] < 2 * coins[i - 1]) {
            continue;
        }
        int maxAmount = 1000;
        bool canPay[maxAmount + 1] = {false};
        canPay[0] = true;

        for (int j = 1; j <= maxAmount; ++j) {
            for (int k = 0; k < i; ++k) {
                if (j >= coins[k] && canPay[j - coins[k]]) {
                    canPay[j] = true;
                    break;
                }
            }
        }

        for (int j = 1; j <= maxAmount; ++j) {
            if (!canPay[j]) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int testCase = 0;
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;

        vector<int> coins(n);
        for (int& coin : coins) {
            cin >> coin;
        }

        ++testCase;
        cout << "Case #" << testCase << ": ";
        if (!canPayAllAmounts(coins)) {
            cout << "Cannot pay some amount\n";
        } else if (!canUseGreedyAlgorithm(coins)) {
            cout << "Cannot use greedy algorithm\n";
        } else {
            cout << "OK\n";
        }
    }

    return 0;
}
