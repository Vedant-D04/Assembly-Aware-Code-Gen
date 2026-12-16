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

    std::unordered_map<int, int> position_map;
    for (int i = 0; i < n; ++i) {
        position_map[sequence[i]] = i;
    }

    for (int i = 0; i < m; ++i) {
        int e;
        std::cin >> e;

        if (position_map.find(e) != position_map.end()) {
            int pos = position_map[e];
            if (pos != 0) {
                // Move the element to the front
                int temp = sequence[pos];
                for (int j = pos; j > 0; --j) {
                    sequence[j] = sequence[j - 1];
                    position_map[sequence[j]] = j;
                }
                sequence[0] = temp;
                position_map[temp] = 0;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << "\n";
    }

    return 0;
}
