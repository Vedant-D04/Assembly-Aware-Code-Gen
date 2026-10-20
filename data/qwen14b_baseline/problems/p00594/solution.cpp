#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    while (std::cin >> n) {
        if (n == 0) break;

        std::vector<int> stars(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> stars[i];
        }

        std::unordered_map<int, int> color_count;
        for (int color : stars) {
            color_count[color]++;
        }

        int majority_color = -1;
        int majority_count = 0;
        for (const auto& entry : color_count) {
            if (entry.second > n / 2) {
                majority_color = entry.first;
                majority_count = entry.second;
                break;
            }
        }

        if (majority_color != -1) {
            std::cout << majority_color << "\n";
        } else {
            std::cout << "NO COLOR\n";
        }
    }

    return 0;
}
