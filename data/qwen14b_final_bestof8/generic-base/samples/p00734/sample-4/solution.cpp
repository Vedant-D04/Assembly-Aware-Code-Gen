#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    while (std::cin >> n >> m && n != 0 && m != 0) {
        std::vector<int> taro(n), hanako(m);
        for (int i = 0; i < n; ++i) std::cin >> taro[i];
        for (int i = 0; i < m; ++i) std::cin >> hanako[i];

        int sum_taro = std::accumulate(taro.begin(), taro.end(), 0);
        int sum_hanako = std::accumulate(hanako.begin(), hanako.end(), 0);

        int diff = sum_taro - sum_hanako;
        int min_sum = INT_MAX;
        int result_taro = -1, result_hanako = -1;

        for (int t : taro) {
            for (int h : hanako) {
                if (t - h == diff / 2 && (diff % 2 == 0 || t + h == diff)) {
                    if (t + h < min_sum) {
                        min_sum = t + h;
                        result_taro = t;
                        result_hanako = h;
                    }
                }
            }
        }

        std::cout << result_taro << " " << result_hanako << "\n";
    }

    return 0;
}
