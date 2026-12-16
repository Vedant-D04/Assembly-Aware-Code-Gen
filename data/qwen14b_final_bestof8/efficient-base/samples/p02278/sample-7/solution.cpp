#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    std::vector<int> w(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> w[i];
    }

    // Calculate the initial cost
    int cost = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (w[i] > w[j]) {
                cost += w[i] + w[j];
            }
        }
    }

    // Output the minimal cost
    std::cout << cost << '\n';

    return 0;
}
