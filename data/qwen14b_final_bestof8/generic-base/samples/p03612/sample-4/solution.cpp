#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> p(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> p[i];
        --p[i]; // Convert to 0-based index
    }

    int swaps = 0;
    for (int i = 0; i < N; ++i) {
        while (p[i] != i) {
            std::swap(p[i], p[p[i]]);
            ++swaps;
        }
    }

    std::cout << swaps << std::endl;
    return 0;
}
