#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    
    // Read the input sequence
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }
    
    // Create a vector to store the result sequence
    std::vector<int> b;
    b.reserve(n);
    
    // Perform the operations
    for (int i = 0; i < n; ++i) {
        // Append the current element to the end of b
        b.push_back(a[i]);
        
        // Reverse the sequence b
        std::reverse(b.begin(), b.end());
    }
    
    // Output the final sequence b
    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            std::cout << " ";
        }
        std::cout << b[i];
    }
    std::cout << std::endl;
    
    return 0;
}
