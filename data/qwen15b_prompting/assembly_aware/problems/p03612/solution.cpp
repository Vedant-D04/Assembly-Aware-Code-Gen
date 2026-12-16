#include <iostream>
#include <vector>

int main() {
    int N;
    std::cin >> N;

    std::vector<int> p(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> p[i];
    }

    int swaps = 0;
    for (int i = 0; i < N - 1; ++i) {
        if (p[i] != i + 1) {
            // Find the correct position of p[i]
            int j = i;
            while (j > 0 && p[j - 1] != i + 1) {
                --j;
            }
            // Swap p[i] with p[j]
            std::swap(p[i], p[j]);
            ++swaps;
        }
    }

    std::cout << swaps << std::endl;

    return 0;
}
