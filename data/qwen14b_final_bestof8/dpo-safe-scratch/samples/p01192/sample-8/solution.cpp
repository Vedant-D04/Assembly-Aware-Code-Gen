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
        } else if (!canUseGreedyAlgorithm(coins)) {
            cout << "Cannot use greedy algorithm" << endl;
        } else {
            cout << "OK" << endl;
        }
        ++testCase;
    }
    return 0;
}
