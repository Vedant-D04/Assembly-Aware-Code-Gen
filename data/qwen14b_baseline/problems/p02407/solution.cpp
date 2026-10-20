#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    
    std::vector<int> sequence(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> sequence[i];
    }
    
    std::reverse(sequence.begin(), sequence.end());
    
    for (int i = 0; i < n; ++i) {
        std::cout << sequence[i];
        if (i < n - 1) {
            std::cout << " ";
        }
    }
    
    return 0;
}
