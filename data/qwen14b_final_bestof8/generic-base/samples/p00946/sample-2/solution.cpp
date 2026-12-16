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

    std::unordered_map<int, int> position_map;
    for (int i = 0; i < n; ++i) {
        position_map[sequence[i]] = i;
    }

    for (int i = 0; i < m; ++i) {
        int e;
        std::cin >> e;

        if (position_map.find(e) == position_map.end()) continue;

        int pos = position_map[e];
        if (pos > 0) {
            std::swap(sequence[pos], sequence[pos - 1]);
            position_map[sequence[pos]] = pos;
            position_map[sequence[pos - 1]] = pos - 1;
        }
    }

    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << '\n';
    }

    return 0;
}
