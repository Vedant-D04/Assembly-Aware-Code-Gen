#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<int> sequence(n);
    for (int i = 0; i < n; ++i) {
        sequence[i] = i + 1;
    }

    std::unordered_map<int, int> position(n);
    for (int i = 0; i < n; ++i) {
        position[sequence[i]] = i;
    }

    for (int i = 0; i < m; ++i) {
        int e;
        std::cin >> e;
        int idx = position[e];
        if (idx != 0) {
            std::swap(sequence[idx], sequence[idx - 1]);
            position[sequence[idx]] = idx;
            position[sequence[idx - 1]] = idx - 1;
        }
    }

    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << "\n";
    }

    return 0;
}
