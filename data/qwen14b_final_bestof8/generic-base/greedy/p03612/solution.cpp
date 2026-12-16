#include <iostream>
#include <vector>
#include <algorithm>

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
            continue;
        }
        int j = i + 1;
        while (p[j] != i + 1) {
            ++j;
        }
        for (int k = j; k > i; --k) {
            std::swap(p[k], p[k - 1]);
            ++swaps;
        }
    }

    std::cout << swaps << std::endl;
    return 0;
}
