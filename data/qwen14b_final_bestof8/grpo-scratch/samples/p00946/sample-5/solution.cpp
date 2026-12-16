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

    // Map to store the current index of each element
    std::unordered_map<int, int> index_map;
    for (int i = 0; i < n; ++i) {
        index_map[sequence[i]] = i;
    }

    // Process each request
    for (int i = 0; i < m; ++i) {
        int e;
        std::cin >> e;

        // Get the current index of the element
        int current_index = index_map[e];

        // Move the element to the front
        if (current_index != 0) {
            // Swap the element with the one at the front
            std::swap(sequence[0], sequence[current_index]);

            // Update the indices in the map
            index_map[sequence[0]] = current_index;
            index_map[e] = 0;
        }
    }

    // Output the final sequence
    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << "\n";
    }

    return 0;
}
