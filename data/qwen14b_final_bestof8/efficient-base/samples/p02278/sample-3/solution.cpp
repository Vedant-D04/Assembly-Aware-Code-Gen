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

    // Sort the array
    std::sort(w.begin(), w.end());

    // Calculate the minimum cost
    long long min_cost = 0;
    for (int i = 1; i < n; ++i) {
        min_cost += w[i] + w[i - 1];
    }

    // Output the result
    std::cout << min_cost << '\n';

    return 0;
}
