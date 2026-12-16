#include <iostream>
using namespace std;

int main() {
    int n, m;
    while (cin >> n >> m && (n || m)) {
        int sum1 = 0, sum2 = 0;
        int taro[100], hana[100];
        
        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
            sum1 += taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hana[i];
            sum2 += hana[i];
        }

        int diff = sum2 - sum1;
        if (diff & 1) { // If diff is odd, no solution exists
            cout << "-1\n";
            continue;
        }
        diff /= 2;

        bool found = false;
        int min_sum = 202; // Max possible sum of two cards (100 + 100 + 2)
        int card1 = -1, card2 = -1;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int delta = hana[j] - taro[i];
                if (delta == diff) {
                    int sum = hana[j] + taro[i];
                    if (sum < min_sum) {
                        min_sum = sum;
                        card1 = taro[i];
                        card2 = hana[j];
                        found = true;
                    }
                }
            }
        }

        if (found) {
            cout << card1 << " " << card2 << "\n";
        } else {
            cout << "-1\n";
        }
    }
    return 0;
}
