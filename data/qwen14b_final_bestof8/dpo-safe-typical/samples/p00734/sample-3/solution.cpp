#include <iostream>
#include <array>
#include <limits>

using namespace std;

constexpr int MAX = 100;

int main() {
    array<int, MAX> taro;
    array<int, MAX> hana;
    int n, m;

    while(cin >> n >> m && (n || m)) {
        int sum1 = 0;
        int sum2 = 0;

        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
            sum1 += taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hana[i];
            sum2 += hana[i];
        }

        if ((sum1 + sum2) % 2 != 0) {
            cout << "-1\n";
            continue;
        }

        int diff = (sum2 - sum1) / 2;
        bool found = false;
        int min_sum = numeric_limits<int>::max();
        int card1 = 0, card2 = 0;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int delta = hana[j] - taro[i];
                if (delta == diff) {
                    int current_sum = hana[j] + taro[i];
                    if (current_sum < min_sum) {
                        min_sum = current_sum;
                        card1 = i;
                        card2 = j;
                        found = true;
                    }
                }
            }
        }

        if (found) {
            cout << taro[card1] << " " << hana[card2] << "\n";
        } else {
            cout << "-1\n";
        }
    }

    return 0;
}
