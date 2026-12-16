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

    int operations = 0;
    for (int i = 0; i < N; ++i) {
        if (p[i] == i) {
            // Find a non-fixed element to swap with
            int j = i + 1;
            while (j < N && p[j] == j) {
                ++j;
            }
            if (j < N) {
                std::swap(p[i], p[j]);
                ++operations;
            }
        }
    }

    std::cout << operations << std::endl;
    return 0;
}
