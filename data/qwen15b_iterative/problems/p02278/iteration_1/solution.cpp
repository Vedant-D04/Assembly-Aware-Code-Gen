#include <iostream>
#include <vector>
#include <numeric>

int main() {
    int n;
    std::cin >> n;

    std::vector<int> weights(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> weights[i];
    }

    // Calculate the minimum cost using the formula for sorting
    int min_cost = n * (n + 1) / 2;

    std::cout << min_cost << std::endl;

    return 0;
}
