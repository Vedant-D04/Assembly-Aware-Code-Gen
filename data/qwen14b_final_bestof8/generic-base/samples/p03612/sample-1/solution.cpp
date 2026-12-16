#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> p(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> p[i];
        p[i]--; // Convert to 0-based index
    }

    int operations = 0;
    for (int i = 0; i < N; ++i) {
        if (p[i] != i) {
            int j = i + 1;
            while (p[j] != i) {
                ++j;
            }
            for (int k = j; k > i; --k) {
                std::swap(p[k], p[k - 1]);
                ++operations;
            }
        }
    }

    std::cout << operations << std::endl;
    return 0;
}
