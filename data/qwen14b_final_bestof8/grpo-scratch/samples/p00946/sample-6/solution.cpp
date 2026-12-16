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

    for (int i = 0; i < m; ++i) {
        int e;
        std::cin >> e;
        if (position.find(e) != position.end()) {
            int idx = position[e];
            int value = sequence[idx];
            sequence.erase(sequence.begin() + idx);
            sequence.insert(sequence.begin(), value);
            // Update positions
            for (int j = idx; j < n; ++j) {
                position[sequence[j]]--;
            }
            position[value] = 0;
        }
    }

    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << '\n';
    }

    return 0;
}
