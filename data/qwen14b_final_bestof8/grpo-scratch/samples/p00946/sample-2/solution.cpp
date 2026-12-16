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

        if (position_map.find(e) != position_map.end()) {
            int pos = position_map[e];
            int value = sequence[pos];

            // Move the element to the front
            for (int j = pos; j > 0; --j) {
                sequence[j] = sequence[j - 1];
                position_map[sequence[j]] = j;
            }
            sequence[0] = value;
            position_map[value] = 0;
        }
    }

    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << '\n';
    }

    return 0;
}
