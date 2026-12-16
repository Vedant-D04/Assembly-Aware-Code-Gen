#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPayAllAmounts(const vector<int>& coins) {
    int maxAmount = 1000; // Assuming we need to check up to 1000 units
    vector<bool> dp(maxAmount + 1, false);
    dp[0] = true;

    for (int coin : coins) {
        for (int i = coin; i <= maxAmount; ++i) {
            dp[i] = dp[i] || dp[i - coin];
        }
    }

    for (int i = 1; i <= maxAmount; ++i) {
        if (!dp[i]) {
            return false;
        }
    }

    return true;
}

bool canUseGreedyAlgorithm(const vector<int>& coins) {
    for (int i = 1; i < coins.size(); ++i) {
        if (coins[i - 1] * 2 >= coins[i]) {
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

        bool canPay = canPayAllAmounts(coins);
        bool canGreedy = canUseGreedyAlgorithm(coins);

        cout << "Case #" << testCase << ": ";
        if (!canPay) {
            cout << "Cannot pay some amount";
        } else if (!canGreedy) {
            cout << "Cannot use greedy algorithm";
        } else {
            cout << "OK";
        }
        cout << endl;

        ++testCase;
    }

    return 0;
}
