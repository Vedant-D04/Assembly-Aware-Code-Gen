#include <iostream>
using namespace std;
#define MAX 100

int taro[MAX+1];
int hana[MAX+1];

int main() {
    int n, m;
    while (cin >> n >> m && (n || m)) {
        int sum1 = 0, sum2 = 0;
        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
            sum1 += taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hana[i];
            sum2 += hana[i];
        }

        int d = (sum2 - sum1 == 1) ? 1 : (sum2 - sum1) / 2;
        taro[n] = 101; hana[m] = 101;
        int card1 = n, card2 = m;
        bool found = false;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (sum1 - taro[i] + hana[j] == sum2 + taro[i] - hana[j]) {
                    if ((hana[j] + taro[i]) < (hana[card2] + taro[card1])) {
                        card1 = i;
                        card2 = j;
                        found = true;
                    }
                }
            }
        }

        if (!found) cout << "-1" << '\n';
        else cout << taro[card1] << " " << hana[card2] << '\n';
    }
    return 0;
}
