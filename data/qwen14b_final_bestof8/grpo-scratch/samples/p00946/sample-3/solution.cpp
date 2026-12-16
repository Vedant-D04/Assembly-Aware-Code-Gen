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
        int request;
        std::cin >> request;

        int currentPos = position[request];
        if (currentPos > 0) {
            // Move the element to the front
            std::swap(sequence[currentPos], sequence[currentPos - 1]);
            position[sequence[currentPos]] = currentPos;
            position[sequence[currentPos - 1]] = currentPos - 1;
        }
    }

    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << '\n';
    }

    return 0;
}
