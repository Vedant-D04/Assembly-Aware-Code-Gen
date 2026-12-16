#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n, m;
    while (std::cin >> n >> m && n + m > 0) {
        std::vector<int> taro(n), hanako(m);
        for (int i = 0; i < n; ++i) std::cin >> taro[i];
        for (int i = 0; i < m; ++i) std::cin >> hanako[i];

        int sum_taro = std::accumulate(taro.begin(), taro.end(), 0);
        int sum_hanako = std::accumulate(hanako.begin(), hanako.end(), 0);

        int diff = sum_taro - sum_hanako;
        int min_sum = 201;

        bool found = false;
        for (int t : taro) {
            for (int h : hanako) {
                int new_diff = (t - h) * 2;
                if (new_diff == diff) {
                    int current_sum = t + h;
                    if (current_sum < min_sum) {
                        min_sum = current_sum;
                        std::cout << t << " " << h << "\n";
                        found = true;
                    }
                }
            }
        }

        if (!found) std::cout << "-1\n";
    }
    return 0;
}
