#include <iostream>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, X;
    std::cin >> N >> X;

    int minNeed = 1001; // Initialize to a value greater than any possible m_i
    int totalNeeded = 0;

    for (int i = 0; i < N; ++i) {
        int m_i;
        std::cin >> m_i;
        minNeed = std::min(minNeed, m_i);
        totalNeeded += m_i;
    }

    int remainingMoto = X - totalNeeded;
    int additionalDoughnuts = remainingMoto / minNeed;

    std::cout << N + additionalDoughnuts << '\n';

    return 0;
}
