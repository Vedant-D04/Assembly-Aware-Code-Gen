#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    int n, m;
    std::cin >> n >> m;

    // Initialize the sequence
    std::vector<int> sequence(n);
    for (int i = 0; i < n; ++i) {
        sequence[i] = i + 1;
    }

    // Map to store the current position of each element
    std::unordered_map<int, int> position;
    for (int i = 0; i < n; ++i) {
        position[sequence[i]] = i;
    }

    // Process each request
    for (int i = 0; i < m; ++i) {
        int e;
        std::cin >> e;

        if (position.find(e) != position.end()) {
            int pos = position[e];

            // Move the element to the front
            if (pos > 0) {
                std::swap(sequence[pos], sequence[pos - 1]);
                position[sequence[pos]] = pos;
                position[sequence[pos - 1]] = pos - 1;
            }
        }
    }

    // Output the final sequence
    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << "\n";
    }

    return 0;
}
