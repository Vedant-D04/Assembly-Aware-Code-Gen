#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;

    std::vector<int> b(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> b[i];
    }

    // Append all elements to the beginning of the vector
    for (int i = 0; i < n; ++i) {
        b.push_back(b[i]);
    }

    // Reverse the vector
    std::reverse(b.begin(), b.end());

    for (int i = 0; i < n; ++i) {
        std::cout << b[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}
