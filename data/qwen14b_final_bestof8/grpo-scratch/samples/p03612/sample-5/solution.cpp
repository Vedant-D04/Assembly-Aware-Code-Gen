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

    std::vector<int> correct(N);
    for (int i = 0; i < N; ++i) {
        correct[i] = i;
    }

    int operations = 0;
    for (int i = 0; i < N; ++i) {
        if (p[i] == i) {
            // Find the next element that is not in the correct position
            int j = i + 1;
            while (j < N && p[j] == j) {
                ++j;
            }
            if (j == N) {
                break; // No more elements to swap
            }
            // Swap p[i] with p[j]
            std::swap(p[i], p[j]);
            ++operations;
        }
    }

    std::cout << operations << std::endl;
    return 0;
}
