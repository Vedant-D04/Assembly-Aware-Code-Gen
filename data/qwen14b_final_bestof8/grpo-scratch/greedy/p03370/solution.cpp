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

    // Sort the doughnut requirements in ascending order
    std::sort(m.begin(), m.end());

    // Calculate the minimum Moto needed to make at least one of each type
    int minMotoNeeded = 0;
    for (int i = 0; i < N; ++i) {
        minMotoNeeded += m[i];
    }

    // Subtract the minimum Moto needed from the total Moto available
    X -= minMotoNeeded;

    // Now, we need to maximize the number of additional doughnuts we can make
    // We start with the smallest doughnut requirement and try to make as many as possible
    int maxDoughnuts = N; // We already have one of each type
    for (int i = 0; i < N; ++i) {
        int additionalDoughnuts = X / m[i];
        maxDoughnuts += additionalDoughnuts;
        X -= additionalDoughnuts * m[i];
    }

    std::cout << maxDoughnuts << std::endl;

    return 0;
}
