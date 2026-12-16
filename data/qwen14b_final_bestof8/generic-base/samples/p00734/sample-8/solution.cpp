#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int n, m;
        cin >> n >> m;
        if (n == 0 && m == 0) break;

        vector<int> taro(n), hanako(m);
        for (int i = 0; i < n; ++i) cin >> taro[i];
        for (int i = 0; i < m; ++i) cin >> hanako[i];

        int sum_taro = accumulate(taro.begin(), taro.end(), 0);
        int sum_hanako = accumulate(hanako.begin(), hanako.end(), 0);
        int diff = sum_taro - sum_hanako;

        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());

        int min_sum = numeric_limits<int>::max();
        int result_taro = -1, result_hanako = -1;

        for (int i = 0; i < n; ++i) {
            int need = diff + taro[i];
            auto it = lower_bound(hanako.begin(), hanako.end(), need);
            if (it != hanako.end() && *it == need) {
                int sum = taro[i] + *it;
                if (sum < min_sum) {
                    min_sum = sum;
                    result_taro = taro[i];
                    result_hanako = *it;
                }
            }
        }

        cout << result_taro << ' ' << result_hanako << '\n';
    }

    return 0;
}
