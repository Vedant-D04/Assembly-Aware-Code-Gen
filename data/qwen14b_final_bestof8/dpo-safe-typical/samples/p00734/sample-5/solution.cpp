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
        if (diff % 2 != 0 || diff == 0) {
            cout << "-1\n";
            continue;
        }
        diff /= 2;

        int min_sum = 202; // Max possible sum of card values (100 + 100)
        int best_taro = -1, best_hana = -1;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int swap_diff = hana[j] - taro[i];
                if (swap_diff == diff) {
                    int sum = taro[i] + hana[j];
                    if (sum < min_sum) {
                        min_sum = sum;
                        best_taro = taro[i];
                        best_hana = hana[j];
                    }
                }
            }
        }

        if (best_taro == -1) {
            cout << "-1\n";
        } else {
            cout << best_taro << " " << best_hana << "\n";
        }
    }
    return 0;
}
