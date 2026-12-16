#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, m;
    while (cin >> n >> m && (n || m)) {
        vector<int> taro(n);
        vector<int> hana(m);
        int sum1 = 0, sum2 = 0;

        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
            sum1 += taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hana[i];
            sum2 += hana[i];
        }

        int d = (sum2 - sum1 + 1) >> 1; // Equivalent to (sum2 - sum1) / 2
        bool found = false;
        int min_pair_sum = INT_MAX;
        int card1 = -1, card2 = -1;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int diff = taro[i] - hana[j];
                if (diff == d) {
                    int pair_sum = taro[i] + hana[j];
                    if (pair_sum < min_pair_sum) {
                        min_pair_sum = pair_sum;
                        card1 = i;
                        card2 = j;
                        found = true;
                    }
                }
            }
        }

        if (!found) {
            cout << "-1\n";
        } else {
            cout << taro[card1] << " " << hana[card2] << "\n";
        }
    }
    return 0;
}
