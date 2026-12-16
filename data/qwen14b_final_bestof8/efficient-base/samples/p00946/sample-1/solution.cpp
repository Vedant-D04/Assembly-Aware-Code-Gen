#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;

    std::vector<int> sequence(n);
    for (int i = 0; i < n; ++i) {
        sequence[i] = i + 1;
    }

    for (int i = 0; i < m; ++i) {
        int e;
        std::cin >> e;
        
        // Find the position of e in the sequence
        auto it = std::find(sequence.begin(), sequence.end(), e);
        if (it != sequence.end()) {
            // Move e to the front
            std::rotate(it, it + 1, sequence.end());
        }
    }

    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << "\n";
    }

    return 0;
}
