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

    // Sort the array to find the smallest requirement
    std::sort(m.begin(), m.end());

    // Calculate the minimum Moto needed to make at least one of each type
    int minMotoNeeded = 0;
    for (int i = 0; i < N; ++i) {
        minMotoNeeded += m[i];
    }

    // Subtract the minimum Moto needed from the total Moto available
    X -= minMotoNeeded;

    // Now, we need to maximize the number of additional doughnuts
    // We can add more of the smallest doughnut type first
    int additionalDoughnuts = X / m[0];

    // The total number of doughnuts is the initial N plus the additional doughnuts
    int totalDoughnuts = N + additionalDoughnuts;

    std::cout << totalDoughnuts << std::endl;

    return 0;
}
