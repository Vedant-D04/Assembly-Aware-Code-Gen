#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool can_pay_all(vector<int>& coins) {
    int max_value = *max_element(coins.begin(), coins.end());
    vector<bool> dp(max_value + 1, false);
    dp[0] = true;
    
    for (int coin : coins) {
        for (int j = max_value; j >= coin; --j) {
            if (dp[j - coin]) {
                dp[j] = true;
            }
        }
    }
    
    for (int i = 1; i <= max_value; ++i) {
        if (!dp[i]) {
            return false;
        }
    }
    return true;
}

bool can_use_greedy(vector<int>& coins) {
    for (int i = 1; i < coins.size(); ++i) {
        if (coins[i] % coins[i - 1] != 0) {
            return false;
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int test_case = 0;
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;
        
        vector<int> coins(n);
        for (int& coin : coins) {
            cin >> coin;
        }
        
        cout << "Case #" << ++test_case << ": ";
        
        if (!can_pay_all(coins)) {
            cout << "Cannot pay some amount\n";
        } else if (!can_use_greedy(coins)) {
            cout << "Cannot use greedy algorithm\n";
        } else {
            cout << "OK\n";
        }
    }
    
    return 0;
}
