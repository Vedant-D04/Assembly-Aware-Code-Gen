#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    while (std::cin >> n >> m && (n != 0 || m != 0)) {
        std::vector<int> taro(n);
        std::vector<int> hanako(m);

        for (int i = 0; i < n; ++i) {
            std::cin >> taro[i];
        }
        for (int i = 0; i < m; ++i) {
            std::cin >> hanako[i];
        }

        int total_taro = std::accumulate(taro.begin(), taro.end(), 0);
        int total_hanako = std::accumulate(hanako.begin(), hanako.end(), 0);

        int diff = total_taro - total_hanako;

        // Sort both arrays to facilitate finding the smallest sum pair
        std::sort(taro.begin(), taro.end());
        std::sort(hanako.begin(), hanako.end());

        int min_sum = INT_MAX;
        int min_taro = -1, min_hanako = -1;

        for (int t : taro) {
            auto it = std::lower_bound(hanako.begin(), hanako.end(), t - diff / 2);
            if (it != hanako.end()) {
                int h = *it;
                int current_diff = std::abs((total_taro - t + h) - (total_hanako - h + t));
                if (current_diff == 0 && (t + h) < min_sum) {
                    min_sum = t + h;
                    min_taro = t;
                    min_hanako = h;
                }
            }
        }

        if (min_taro != -1 && min_hanako != -1) {
            std::cout << min_taro << " " << min_hanako << "\n";
        } else {
            std::cout << "-1\n";
        }
    }

    return 0;
}
