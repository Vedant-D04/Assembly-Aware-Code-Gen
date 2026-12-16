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

        int sum_taro = 0, sum_hanako = 0;
        for (int i = 0; i < n; ++i) sum_taro += taro[i];
        for (int i = 0; i < m; ++i) sum_hanako += hanako[i];

        int diff = sum_taro - sum_hanako;
        int min_sum = 201; // Since each score is <= 100, the max possible sum of two scores is 200
        int result_taro = -1, result_hanako = -1;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int new_diff = (taro[i] - hanako[j]) * 2;
                if (new_diff == diff && (taro[i] + hanako[j]) < min_sum) {
                    min_sum = taro[i] + hanako[j];
                    result_taro = taro[i];
                    result_hanako = hanako[j];
                }
            }
        }

        if (result_taro != -1) {
            std::cout << result_taro << ' ' << result_hanako << '\n';
        } else {
            std::cout << "-1\n";
        }
    }

    return 0;
}
