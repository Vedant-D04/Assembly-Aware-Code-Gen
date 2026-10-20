#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    
    std::vector<int> diameters(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> diameters[i];
    }
    
    // Sort the diameters in descending order
    std::sort(diameters.begin(), diameters.end(), std::greater<int>());
    
    int max_layers = 1;
    for (int i = 1; i < N; ++i) {
        if (diameters[i] < diameters[i - 1]) {
            ++max_layers;
        }
    }
    
    std::cout << max_layers << std::endl;
    
    return 0;
}
