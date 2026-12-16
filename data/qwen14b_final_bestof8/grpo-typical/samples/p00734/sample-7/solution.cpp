#include <iostream>
using namespace std;
#define MAX 100

int taro[MAX + 1];
int hana[MAX + 1];

int main() {
    int n, m;
    while (cin >> n >> m && (n || m)) {
        int sum1 = 0, sum2 = 0;
        bool found = false;
        int min_diff = 201; // Max possible difference (100 + 100)
        int best_i = -1, best_j = -1;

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

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int delta = hana[j] - taro[i];
                if (delta == diff) {
                    found = true;
                    if (taro[i] + hana[j] < min_diff) {
                        min_diff = taro[i] + hana[j];
                        best_i = i;
                        best_j = j;
                    }
                }
            }
        }

        if (found) {
            cout << taro[best_i] << " " << hana[best_j] << "\n";
        } else {
            cout << "-1\n";
        }
    }
    return 0;
}
