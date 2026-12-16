#include <iostream>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;

    // Initialize the sequence
    std::vector<int> sequence(n);
    for (int i = 0; i < n; ++i) {
        sequence[i] = i + 1;
    }

    // Process each request
    for (int i = 0; i < m; ++i) {
        int e;
        std::cin >> e;
        
        // Find the position of the element to move
        int pos = e - 1;
        
        // Move the element to the front
        if (pos != 0) {
            int value = sequence[pos];
            for (int j = pos; j > 0; --j) {
                sequence[j] = sequence[j - 1];
            }
            sequence[0] = value;
        }
    }

    // Output the final sequence
    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i] << '\n';
    }

    return 0;
}
