#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int case_num = 0;
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;
        
        vector<int> coins(n);
        for (int &c : coins) cin >> c;
        
        // Check if every number can be paid
        bool can_pay_all = true;
        for (int i = 1; i <= 1000; ++i) {
            bool can_pay = false;
            for (int j = 0; j < n && !can_pay; ++j) {
                if (i >= coins[j]) {
                    can_pay = true;
                    i -= coins[j];
                }
            }
            if (!can_pay) {
                can_pay_all = false;
                break;
            }
        }
        
        if (!can_pay_all) {
            cout << "Case #" << ++case_num << ": Cannot pay some amount\n";
            continue;
        }
        
        // Check if greedy algorithm works
        bool greedy_works = true;
        for (int i = 1; i <= 1000; ++i) {
            int greedy_coins = 0;
            int remaining = i;
            for (int j = n - 1; j >= 0 && remaining > 0; --j) {
                greedy_coins += remaining / coins[j];
                remaining %= coins[j];
            }
            
            int optimal_coins = INT_MAX;
            for (int mask = 0; mask < (1 << n); ++mask) {
                int sum = 0, count = 0;
                for (int j = 0; j < n; ++j) {
                    if (mask & (1 << j)) {
                        sum += coins[j];
                        count++;
                    }
                }
                if (sum == i) {
                    optimal_coins = min(optimal_coins, count);
                }
            }
            
            if (greedy_coins != optimal_coins) {
                greedy_works = false;
                break;
            }
        }
        
        if (!greedy_works) {
            cout << "Case #" << ++case_num << ": Cannot use greedy algorithm\n";
        } else {
            cout << "Case #" << ++case_num << ": OK\n";
        }
    }
}
