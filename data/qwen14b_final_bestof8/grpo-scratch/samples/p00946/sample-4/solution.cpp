#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    int n, m;
    std::cin >> n >> m;

    // Initialize the sequence
    std::vector<int> sequence(n);
    for(int i = 0; i < n; ++i) {
        sequence[i] = i + 1;
    }

    // Map to store the current position of each element
    std::unordered_map<int, int> position;
    for(int i = 0; i < n; ++i) {
        position[sequence[i]] = i;
    }

    // Process each request
    for(int i = 0; i < m; ++i) {
        int request;
        std::cin >> request;

        if(position.find(request) == position.end()) {
            continue; // If the request is not found, skip it
        }

        int index = position[request];
        // Move the element to the front
        if(index > 0) {
            std::rotate(sequence.begin() + index - 1, sequence.begin() + index, sequence.begin());
            position[sequence[index - 1]] = index - 1;
        }
        position[request] = 0;
    }

    // Output the final sequence
    for(int i = 0; i < n; ++i) {
        std::cout << sequence[i] << std::endl;
    }

    return 0;
}
