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
        if (diff % 2 != 0) {
            std::cout << "-1\n";
            continue;
        }
        diff /= 2;

        std::sort(taro.begin(), taro.end());
        std::sort(hanako.begin(), hanako.end());

        bool found = false;
        for (int i = 0; i < n; ++i) {
            int target = taro[i] - diff;
            auto it = std::lower_bound(hanako.begin(), hanako.end(), target);
            if (it != hanako.end() && *it == target) {
                std::cout << taro[i] << " " << *it << "\n";
                found = true;
                break;
            }
        }

        if (!found) {
            std::cout << "-1\n";
        }
    }

    return 0;
}
