#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    while (std::cin >> n >> m && (n || m)) {
        std::vector<int> taro(n);
        std::vector<int> hanako(m);
        int sum_taro = 0, sum_hanako = 0;

        for (int i = 0; i < n; ++i) {
            std::cin >> taro[i];
            sum_taro += taro[i];
        }
        for (int i = 0; i < m; ++i) {
            std::cin >> hanako[i];
            sum_hanako += hanako[i];
        }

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
