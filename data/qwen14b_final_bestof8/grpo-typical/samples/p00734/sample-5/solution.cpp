#include <iostream>
#include <vector>
#include <limits>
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

        int diff = sum2 - sum1;
        if (diff % 2 != 0) {
            cout << "-1\n";
            continue;
        }
        diff /= 2;

        int min_sum = numeric_limits<int>::max();
        int card1 = -1, card2 = -1;
        bool found = false;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int delta = hana[j] - taro[i];
                if (delta == diff) {
                    int current_sum = taro[i] + hana[j];
                    if (current_sum < min_sum) {
                        min_sum = current_sum;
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
