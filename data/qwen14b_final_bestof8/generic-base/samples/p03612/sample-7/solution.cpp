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
    for (int i = 0; i < N; ++i) {
        if (p[i] == i + 1) {
            int j = i + 1;
            while (j < N && p[j] == j + 1) {
                ++j;
            }
            if (j < N) {
                std::swap(p[i], p[j]);
                ++swaps;
            }
        }
    }

    std::cout << swaps << std::endl;
    return 0;
}
