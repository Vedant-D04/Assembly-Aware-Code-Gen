#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, X;
    std::cin >> N >> X;
    std::vector<int> mi(N);
    for (auto &v : mi) std::cin >> v;

    // Sort the doughnut requirements
    std::sort(mi.begin(), mi.end());

    // Calculate the minimum Moto needed for at least one of each type
    int min_needed = 0;
    for (int i = 0; i < N; ++i) {
        min_needed += mi[i];
    }

    // Subtract the minimum needed from total Moto
    X -= min_needed;

    // Now, we can distribute the remaining Moto to maximize the number of doughnuts
    // We start with the smallest doughnut requirement and try to add as many as possible
    int max_doughnuts = N; // At least one of each type
    for (int i = 0; i < N; ++i) {
        max_doughnuts += X / mi[i];
        X %= mi[i];
    }

    std::cout << max_doughnuts << std::endl;
    return 0;
}
