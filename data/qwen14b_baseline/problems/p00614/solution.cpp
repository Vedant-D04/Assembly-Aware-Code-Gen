#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    vector<int> denominations = {1, 5, 10, 50, 100, 500};
    
    int P, N1, N5, N10, N50, N100, N500;
    while (cin >> P) {
        if (P == 0) break;
        
        cin >> N1 >> N5 >> N10 >> N50 >> N100 >> N500;
        vector<int> coins = {N1, N5, N10, N50, N100, N500};
        
        int total_coins = 0;
        int change = P;
        
        // Try to use the largest denomination first
        for (int i = 5; i >= 0; --i) {
            int num_coins = min(change / denominations[i], coins[i]);
            total_coins += num_coins;
            change -= num_coins * denominations[i];
        }
        
        // Calculate the minimum number of coins for change
        int min_change_coins = 0;
        for (int i = 5; i >= 0; --i) {
            if (change >= denominations[i]) {
                min_change_coins += change / denominations[i];
                change %= denominations[i];
            }
        }
        
        cout << total_coins + min_change_coins << endl;
    }
    
    return 0;
}
