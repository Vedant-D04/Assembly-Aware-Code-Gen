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

        // Get the current position of the element
        int current_pos = position[e];

        // Move the element to the front
        if (current_pos > 0) {
            // Shift elements to the right
            for (int j = current_pos; j > 0; --j) {
                sequence[j] = sequence[j - 1];
                position[sequence[j]] = j;
            }
            // Place the element at the front
            sequence[0] = e;
            position[e] = 0;
        }
    }

    // Output the final sequence
    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << std::endl;
    }

    return 0;
}
