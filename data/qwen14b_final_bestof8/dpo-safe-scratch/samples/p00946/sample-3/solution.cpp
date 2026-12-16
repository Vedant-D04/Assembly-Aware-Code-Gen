#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;

    // Initialize the sequence
    std::vector<int> sequence(n);
    std::unordered_map<int, int> indexMap;

    for (int i = 0; i < n; ++i) {
        sequence[i] = i + 1;
        indexMap[i + 1] = i;
    }

    // Process each request
    while (m--) {
        int e;
        std::cin >> e;

        // Get the current index of the element
        int currentIndex = indexMap[e];

        // Move the element to the front
        if (currentIndex != 0) {
            // Remove the element from its current position
            std::swap(sequence[currentIndex], sequence[currentIndex - 1]);
            indexMap[sequence[currentIndex]] = currentIndex;
            indexMap[sequence[currentIndex - 1]] = currentIndex - 1;

            // Move the element to the front
            for (int i = currentIndex - 1; i > 0; --i) {
                std::swap(sequence[i], sequence[i - 1]);
                indexMap[sequence[i]] = i;
                indexMap[sequence[i - 1]] = i - 1;
            }
            indexMap[e] = 0;
        }
    }

    // Output the final sequence
    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << "\n";
    }

    return 0;
}
