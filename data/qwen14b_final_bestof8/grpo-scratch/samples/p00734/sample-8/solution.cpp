#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>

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

        int taro_sum = accumulate(taro.begin(), taro.end(), 0);
        int hanako_sum = accumulate(hanako.begin(), hanako.end(), 0);

        int diff = taro_sum - hanako_sum;
        if (diff % 2 != 0) {
            cout << "-1\n";
            continue;
        }

        diff /= 2;

        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());

        int min_pair_sum = numeric_limits<int>::max();
        pair<int, int> result(-1, -1);

        for (int i = 0; i < n; ++i) {
            int target = taro[i] - diff;
            auto it = lower_bound(hanako.begin(), hanako.end(), target);
            if (it != hanako.end() && *it == target) {
                int pair_sum = taro[i] + *it;
                if (pair_sum < min_pair_sum) {
                    min_pair_sum = pair_sum;
                    result = {taro[i], *it};
                }
            }
        }

        if (result.first == -1) {
            cout << "-1\n";
        } else {
            cout << result.first << " " << result.second << "\n";
        }
    }

    return 0;
}
