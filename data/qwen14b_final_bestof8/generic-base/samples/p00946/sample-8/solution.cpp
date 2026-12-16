#include <iostream>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;
    
    // Initialize the sequence
    std::vector<int> seq(n);
    for (int i = 0; i < n; ++i) {
        seq[i] = i + 1;
    }
    
    // Process each request
    for (int i = 0; i < m; ++i) {
        int e;
        std::cin >> e;
        
        // Find the position of e in the sequence
        auto it = std::find(seq.begin(), seq.end(), e);
        
        if (it != seq.end()) {
            // Move e to the front
            seq.erase(it);
            seq.insert(seq.begin(), e);
        }
    }
    
    // Output the final sequence
    for (int i = 0; i < n; ++i) {
        std::cout << seq[i] << "\n";
    }
    
    return 0;
}
