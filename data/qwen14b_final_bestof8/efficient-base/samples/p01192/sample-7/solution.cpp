#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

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
        for (int i = 0; i < n; ++i) {
            cin >> coins[i];
        }

        bool canPayAll = true;
        bool greedyOptimal = true;

        // Check if all amounts from 1 to 999 can be paid
        for (int amount = 1; amount <= 999; ++amount) {
            int remaining = amount;
            bool usedGreedy = true;
            for (int i = n - 1; i >= 0 && remaining > 0; --i) {
                if (remaining < coins[i]) continue;
                int count = remaining / coins[i];
                remaining %= coins[i];
                if (usedGreedy && count != 0) {
                    usedGreedy = false;
                }
            }
            if (remaining != 0) {
                canPayAll = false;
            }
            if (!usedGreedy) {
                greedyOptimal = false;
            }
        }

        cout << "Case #" << testCase << ": ";
        if (!canPayAll) {
            cout << "Cannot pay some amount\n";
        } else if (!greedyOptimal) {
            cout << "Cannot use greedy algorithm\n";
        } else {
            cout << "OK\n";
        }
    }

    return 0;
}
