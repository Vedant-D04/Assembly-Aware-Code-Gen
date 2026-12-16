#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, X;
    std::cin >> N >> X;

    std::vector<int> m(N);
    int total_min_needed = 0;
    for (int i = 0; i < N; ++i) {
        std::cin >> m[i];
        total_min_needed += m[i];
    }

    // If the total minimum needed is already more than X, we can't make any doughnuts
    if (total_min_needed > X) {
        std::cout << 0;
        return 0;
    }

    // Subtract the minimum needed from X to get the remaining Moto
    X -= total_min_needed;

    // Sort the doughnut requirements in ascending order
    std::sort(m.begin(), m.end());

    // Calculate the maximum number of additional doughnuts we can make
    int max_additional_doughnuts = 0;
    for (int i = 0; i < N; ++i) {
        if (X >= m[i]) {
            max_additional_doughnuts += X / m[i];
            X %= m[i];
        }
    }

    // The total number of doughnuts is the initial N plus the additional doughnuts
    std::cout << N + max_additional_doughnuts;

    return 0;
}
