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

    // Sort the doughnut requirements
    std::sort(m.begin(), m.end());

    // First, make at least one of each kind
    int total_made = N;
    X -= std::accumulate(m.begin(), m.end(), 0);

    // Now, try to make as many additional doughnuts as possible
    int max_additional = 0;
    for (int i = 0; i < N; ++i) {
        max_additional += X / m[i];
        X %= m[i];
    }

    std::cout << total_made + max_additional << std::endl;

    return 0;
}
