#include <iostream>
#include <array>

using namespace std;

constexpr int MAX = 100;

int main() {
    int n, m;
    array<int, MAX> taro;
    array<int, MAX> hana;

    while (cin >> n >> m && (n || m)) {
        int sum1 = 0;
        int sum2 = 0;
        bool found = false;
        int min_pair_sum = 202; // Max possible sum of two cards (100 + 100)
        int card1 = -1;
        int card2 = -1;

        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
            sum1 += taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hana[i];
            sum2 += hana[i];
        }

        int diff = (sum2 - sum1 + 1) / 2;
        if ((sum2 - sum1) % 2 != 0) {
            cout << "-1\n";
            continue;
        }

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int new_diff = (taro[i] - hana[j]);
                if (new_diff == diff) {
                    int pair_sum = taro[i] + hana[j];
                    if (pair_sum < min_pair_sum) {
                        min_pair_sum = pair_sum;
                        card1 = i;
                        card2 = j;
                        found = true;
                    }
                } else if (new_diff == -diff) {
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
