#include <iostream>
#include <vector>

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
        if (p[i] == i) {
            // Find the next non-fixed element to swap with
            for (int j = i + 1; j < N; ++j) {
                if (p[j] != j) {
                    std::swap(p[i], p[j]);
                    ++swaps;
                    break;
                }
            }
        }
    }

    std::cout << swaps << std::endl;
    return 0;
}
