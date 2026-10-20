#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    while (std::cin >> n && n != 0) {
        std::vector<int> a(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> a[i];
        }

        int max_sum = a[0];
        int current_sum = a[0];

        for (int i = 1; i < n; ++i) {
            current_sum = std::max(a[i], current_sum + a[i]);
            max_sum = std::max(max_sum, current_sum);
        }

        std::cout << max_sum << '\n';
    }

    return 0;
}
