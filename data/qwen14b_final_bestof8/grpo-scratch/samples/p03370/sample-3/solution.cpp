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

    // Sort the doughnuts by the amount of Moto needed in ascending order
    std::sort(m.begin(), m.end());

    // Calculate the minimum Moto needed to make at least one of each kind
    int min_needed = 0;
    for (int i = 0; i < N; ++i) {
        min_needed += m[i];
    }

    // Subtract the minimum needed from the total Moto to get the remaining Moto
    int remaining = X - min_needed;

    // Now, we need to distribute the remaining Moto to maximize the number of doughnuts
    // We start with making one of each kind, so we have N doughnuts already
    int total_doughnuts = N;

    // Try to make more doughnuts with the remaining Moto
    for (int i = 0; i < N; ++i) {
        int additional = remaining / m[i];
        if (additional > 0) {
            total_doughnuts += additional;
            remaining -= additional * m[i];
        }
    }

    std::cout << total_doughnuts << std::endl;
    return 0;
}
