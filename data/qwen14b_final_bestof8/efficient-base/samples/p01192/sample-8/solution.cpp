#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPayAllAmounts(const vector<int>& coins) {
    int maxCoin = *max_element(coins.begin(), coins.end());
    vector<bool> dp(maxCoin + 1, false);
    dp[0] = true;

    for (int coin : coins) {
        for (int i = maxCoin; i >= coin; --i) {
            if (dp[i - coin]) {
                dp[i] = true;
            }
        }
    }

    for (int i = 1; i <= maxCoin; ++i) {
        if (!dp[i]) {
            return false;
        }
    }

    return true;
}

bool canUseGreedyAlgorithm(const vector<int>& coins) {
    for (size_t i = 1; i < coins.size(); ++i) {
        if (coins[i] % coins[i - 1] != 0) {
            return false;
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
        ++testCase;

        vector<int> coins(n);
        for (int& coin : coins) {
            cin >> coin;
        }

        if (!canPayAllAmounts(coins)) {
            cout << "Case #" << testCase << ": Cannot pay some amount\n";
        } else if (!canUseGreedyAlgorithm(coins)) {
            cout << "Case #" << testCase << ": Cannot use greedy algorithm\n";
        } else {
            cout << "Case #" << testCase << ": OK\n";
        }
    }

    return 0;
}
