#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;

    std::vector<int> sequence(n);
    for (int i = 0; i < n; ++i) {
        sequence[i] = i + 1;
    }

    std::unordered_map<int, int> position;
    for (int i = 0; i < n; ++i) {
        position[sequence[i]] = i;
    }

    while (m--) {
        int e;
        std::cin >> e;

        if (position.count(e)) {
            int pos = position[e];
            if (pos > 0) {
                std::swap(sequence[pos], sequence[pos - 1]);
                position[sequence[pos]] = pos;
                position[sequence[pos - 1]] = pos - 1;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << '\n';
    }

    return 0;
}
