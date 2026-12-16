#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

bool canPayAllAmounts(const vector<int>& coins) {
    int maxAmount = accumulate(coins.begin(), coins.end(), 0);
    vector<bool> dp(maxAmount + 1, false);
    dp[0] = true;
    
    for (int coin : coins) {
        for (int j = maxAmount; j >= coin; --j) {
            dp[j] |= dp[j - coin];
        }
    }
    
    for (int i = 1; i <= maxAmount; ++i) {
        if (!dp[i]) return false;
    }
    
    return true;
}

bool greedyAlgorithmOptimal(const vector<int>& coins) {
    for (int i = 1; i < coins.size(); ++i) {
        if (coins[i] % coins[i - 1] != 0) return false;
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
        for (int& coin : coins) {
            cin >> coin;
        }
        
        cout << "Case #" << testCase++ << ": ";
        
        if (!canPayAllAmounts(coins)) {
            cout << "Cannot pay some amount\n";
        } else if (!greedyAlgorithmOptimal(coins)) {
            cout << "Cannot use greedy algorithm\n";
        } else {
            cout << "OK\n";
        }
    }
    
    return 0;
}
