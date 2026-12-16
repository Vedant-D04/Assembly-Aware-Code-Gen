#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int main() {
    while (true) {
        int n, m;
        cin >> n >> m;
        if (n == 0 && m == 0) break;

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

        vector<pair<int, int>> exchanges;
        for (int t : taro) {
            for (int h : hanako) {
                exchanges.emplace_back(abs(sum_taro - sum_hanako + 2 * (h - t)), t, h);
            }
        }

        sort(exchanges.begin(), exchanges.end());

        if (exchanges[0].first == 0) {
            cout << exchanges[0].second << " " << exchanges[0].third << "\n";
        } else {
            cout << "-1\n";
        }
    }
    return 0;
}
