#include <iostream>
using namespace std;

constexpr int MAX = 100;
int taro[MAX], hana[MAX];

int main() {
    int n, m;
    while (cin >> n >> m && (n || m)) {
        int sum1 = 0, sum2 = 0;
        bool found = false;
        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
            sum1 += taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hana[i];
            sum2 += hana[i];
        }

        int diff = sum2 - sum1;
        taro[n] = 101; hana[m] = 101;
        int card1 = n, card2 = m;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int new_sum1 = sum1 - taro[i] + hana[j];
                int new_sum2 = sum2 + taro[i] - hana[j];
                if (new_sum1 == new_sum2) {
                    if ((hana[j] + taro[i]) < (hana[card2] + taro[card1])) {
                        card1 = i;
                        card2 = j;
                        found = true;
                    }
                }
            }
        }
        if (!found) cout << "-1\n";
        else cout << taro[card1] << " " << hana[card2] << "\n";
    }
    return 0;
}
