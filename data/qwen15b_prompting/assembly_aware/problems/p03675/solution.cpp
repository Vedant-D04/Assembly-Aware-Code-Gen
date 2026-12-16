#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;

    std::vector<int> b(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> b[i];
    }

    // Perform the operations
    for (int i = 0; i < n; ++i) {
        if (i % 2 == 0) {
            // Append a_i to the end of b
            b.push_back(b[i]);
        } else {
            // Reverse the order of the elements in b
            std::reverse(b.begin(), b.end());
        }
    }

    // Print the result
    for (int i = 0; i < n; ++i) {
        std::cout << b[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}
