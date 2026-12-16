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

    int operations = 0;
    for (int i = 0; i < N; ++i) {
        if (p[i] == i + 1) {
            continue;
        }
        int j = i + 1;
        while (p[j] != i + 1) {
            ++j;
        }
        while (j > i) {
            std::swap(p[j], p[j - 1]);
            ++operations;
            --j;
        }
    }

    std::cout << operations << std::endl;
    return 0;
}
