#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, X;
    std::cin >> N >> X;

    std::vector<int> m(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> m[i];
    }

    // Sort the ingredients in ascending order
    std::sort(m.begin(), m.end());

    // Calculate the minimum Moto needed to make one of each type of doughnut
    int min_needed = 0;
    for (int i = 0; i < N; ++i) {
        min_needed += m[i];
    }

    // Subtract the minimum needed from the total Moto available
    X -= min_needed;

    // Now, we need to distribute the remaining Moto to maximize the total number of doughnuts
    int max_doughnuts = N; // Start with one of each type

    // Try to add more doughnuts of the cheapest type
    while (X >= m[0]) {
        X -= m[0];
        ++max_doughnuts;
    }

    std::cout << max_doughnuts << std::endl;

    return 0;
}
