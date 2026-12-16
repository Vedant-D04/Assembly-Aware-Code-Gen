#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    while (true) {
        int n, m;
        cin >> n >> m;
        if (n == 0 && m == 0) break;

        vector<int> taro(n);
        vector<int> hanako(m);
        int total_taro = 0, total_hanako = 0;

        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
            total_taro += taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hanako[i];
            total_hanako += hanako[i];
        }

        if (total_taro == total_hanako) {
            cout << "-1\n";
            continue;
        }

        int diff = abs(total_taro - total_hanako);
        bool found = false;
        int min_sum = INT_MAX;
        int taro_card = -1, hanako_card = -1;

        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());

        for (int i = 0; i < n; ++i) {
            int target = taro[i] + diff;
            auto it = lower_bound(hanako.begin(), hanako.end(), target);
            if (it != hanako.end() && *it == target) {
                int sum = taro[i] + *it;
                if (sum < min_sum) {
                    min_sum = sum;
                    taro_card = taro[i];
                    hanako_card = *it;
                    found = true;
                }
            }
        }

        for (int i = 0; i < m; ++i) {
            int target = hanako[i] + diff;
            auto it = lower_bound(taro.begin(), taro.end(), target);
            if (it != taro.end() && *it == target) {
                int sum = hanako[i] + *it;
                if (sum < min_sum) {
                    min_sum = sum;
                    taro_card = *it;
                    hanako_card = hanako[i];
                    found = true;
                }
            }
        }

        if (found) {
            cout << taro_card << " " << hanako_card << "\n";
        } else {
            cout << "-1\n";
        }
    }

    return 0;
}
