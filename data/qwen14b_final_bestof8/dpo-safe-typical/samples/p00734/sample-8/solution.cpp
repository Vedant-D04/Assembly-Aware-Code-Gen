#include <iostream>
using namespace std;

const short MAX = 100;

short taro[MAX + 1];
short hana[MAX + 1];

int main(int argc, char const *argv[]) {
    short n, m;
    short card1, card2;

    while (cin >> n >> m && (n || m)) {
        short sum1 = 0;
        short sum2 = 0;
        bool flag = false;

        for (short i = 0; i < n; ++i) {
            cin >> taro[i];
            sum1 += taro[i];
        }
        for (short i = 0; i < m; ++i) {
            cin >> hana[i];
            sum2 += hana[i];
        }

        short diff = sum2 - sum1;
        taro[n] = 101;
        hana[m] = 101;
        card1 = n;
        card2 = m;

        if (diff % 2 == 0) {
            diff /= 2;
            for (short i = 0; i < n; ++i) {
                for (short j = 0; j < m; ++j) {
                    if (taro[i] - hana[j] == diff) {
                        if (hana[j] + taro[i] < hana[card2] + taro[card1]) {
                            card1 = i;
                            card2 = j;
                            flag = true;
                        }
                    }
                }
            }
        } else {
            // Handle the case when diff is odd
            // This can be done by checking if exchanging cards results in an odd/even sum
            for (short i = 0; i < n; ++i) {
                for (short j = 0; j < m; ++j) {
                    if (taro[i] - hana[j] == diff + 1) {
                        if (hana[j] + taro[i] < hana[card2] + taro[card1]) {
                            card1 = i;
                            card2 = j;
                            flag = true;
                        }
                    }
                }
            }
        }

        if (!flag) cout << "-1" << '\n';
        else cout << taro[card1] << " " << hana[card2] << '\n';
    }

    return 0;
}
