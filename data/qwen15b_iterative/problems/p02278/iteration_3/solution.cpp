#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;

    std::vector<int> weights(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> weights[i];
    }

    // Sort the weights array
    std::sort(weights.begin(), weights.end());

    // Calculate the minimum cost using the formula for sorting
    int min_cost = 0;
    for (int i = 0; i < n; ++i) {
        min_cost += weights[i] * (n - i);
    }

    std::cout << min_cost << std::endl;

    return 0;
}
