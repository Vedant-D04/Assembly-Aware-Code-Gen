#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    while (std::cin >> n && n != 0) {
        std::vector<int> scores(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> scores[i];
        }

        std::sort(scores.begin(), scores.end());

        int min_diff = 1000000;
        for (int i = 0; i < n - 1; ++i) {
            min_diff = std::min(min_diff, scores[i + 1] - scores[i]);
        }

        std::cout << min_diff << '\n';
    }

    return 0;
}
