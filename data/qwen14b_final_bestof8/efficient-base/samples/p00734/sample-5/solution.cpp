#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    while (cin >> n >> m && n + m > 0) {
        vector<int> taro(n);
        vector<int> hanako(m);
        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hanako[i];
        }

        int sum_taro = accumulate(taro.begin(), taro.end(), 0);
        int sum_hanako = accumulate(hanako.begin(), hanako.end(), 0);

        int min_diff = INT_MAX;
        int exchange_taro = -1;
        int exchange_hanako = -1;

        for (int t : taro) {
            for (int h : hanako) {
                int diff = (sum_taro - t + h) - (sum_hanako - h + t);
                if (diff == 0) {
                    if (t + h < min_diff || (t + h == min_diff && t < exchange_taro)) {
                        min_diff = t + h;
                        exchange_taro = t;
                        exchange_hanako = h;
                    }
                } else if (diff < 0) {
                    int new_diff = abs(diff);
                    if (new_diff < min_diff || (new_diff == min_diff && t + h < min_diff)) {
                        min_diff = new_diff;
                        exchange_taro = t;
                        exchange_hanako = h;
                    }
                }
            }
        }

        if (exchange_taro == -1) {
            cout << "-1\n";
        } else {
            cout << exchange_taro << " " << exchange_hanako << "\n";
        }
    }

    return 0;
}
