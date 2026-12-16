#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_case = 1;
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;

        vector<int> coins(n);
        for (int i = 0; i < n; ++i) {
            cin >> coins[i];
        }

        bool can_pay_all = true;
        bool greedy_correct = true;

        for (int amount = 1; amount <= 1000; ++amount) {
            int needed_coins = 1001;
            vector<int> greedy_coins(n, 0);

            // Try to find the minimum number of coins using greedy algorithm
            int remaining = amount;
            for (int i = n - 1; i >= 0 && remaining > 0; --i) {
                greedy_coins[i] = remaining / coins[i];
                remaining %= coins[i];
            }
            if (remaining != 0) {
                can_pay_all = false;
            } else {
                int greedy_count = accumulate(greedy_coins.begin(), greedy_coins.end(), 0);

                // Check if there's a way to use fewer coins
                for (int i = 1; i <= amount; ++i) {
                    if (i == coins[0]) continue;
                    vector<int> dp(i + 1, 1001);
                    dp[0] = 0;
                    for (int j = 0; j < n; ++j) {
                        for (int k = coins[j]; k <= i; ++k) {
                            dp[k] = min(dp[k], dp[k - coins[j]] + 1);
                        }
                    }
                    if (dp[i] < greedy_count) {
                        greedy_correct = false;
                        break;
                    }
                }
                if (!greedy_correct) break;
            }
        }

        cout << "Case #" << test_case << ": ";
        if (!can_pay_all) {
            cout << "Cannot pay some amount\n";
        } else if (!greedy_correct) {
            cout << "Cannot use greedy algorithm\n";
        } else {
            cout << "OK\n";
        }
        ++test_case;
    }

    return 0;
}
