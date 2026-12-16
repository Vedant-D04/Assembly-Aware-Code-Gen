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
        int element;
        std::cin >> element;

        if (position.find(element) == position.end()) continue;

        int index = position[element];
        if (index != 0) {
            // Move the element to the front
            std::swap(sequence[0], sequence[index]);
            // Update the positions
            position[sequence[index]] = index;
            position[sequence[0]] = 0;
        }
    }

    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << "\n";
    }

    return 0;
}
