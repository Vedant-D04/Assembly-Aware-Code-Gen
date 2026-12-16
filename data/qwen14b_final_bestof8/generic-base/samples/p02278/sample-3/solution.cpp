#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> w(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> w[i];
    }

    // Sort the array to find the minimum cost swaps
    std::sort(w.begin(), w.end());

    // Calculate the minimum cost
    int min_cost = 0;
    for (int i = 0; i < n - 1; ++i) {
        min_cost += w[i] + w[i + 1];
    }

    std::cout << min_cost << std::endl;

    return 0;
}
