#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    while (true) {
        int n, m;
        cin >> n >> m;
        if (n == 0 && m == 0) break;

        vector<int> taro(n), hanako(m);
        int sum_taro = 0, sum_hanako = 0;

        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
            sum_taro += taro[i];
        }

        for (int i = 0; i < m; ++i) {
            cin >> hanako[i];
            sum_hanako += hanako[i];
        }

        int diff = sum_taro - sum_hanako;

        if (diff % 2 != 0) {
            cout << "-1\n";
            continue;
        }

        diff /= 2;

        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());

        bool found = false;
        int min_sum = INT_MAX;
        int result_taro = -1, result_hanako = -1;

        for (int i = 0; i < n; ++i) {
            int target = taro[i] - diff;
            auto it = lower_bound(hanako.begin(), hanako.end(), target);

            if (it != hanako.end() && *it == target) {
                if (taro[i] + *it < min_sum) {
                    min_sum = taro[i] + *it;
                    result_taro = taro[i];
                    result_hanako = *it;
                    found = true;
                }
            }
        }

        if (found) {
            cout << result_taro << " " << result_hanako << "\n";
        } else {
            cout << "-1\n";
        }
    }

    return 0;
}
