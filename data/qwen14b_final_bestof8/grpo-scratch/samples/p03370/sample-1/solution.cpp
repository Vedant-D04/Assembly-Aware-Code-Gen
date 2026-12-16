#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, X;
    std::cin >> N >> X;
    
    std::vector<int> m(N);
    for(int i = 0; i < N; ++i) {
        std::cin >> m[i];
    }
    
    // Sort the doughnut requirements
    std::sort(m.begin(), m.end());
    
    // Calculate the minimum Moto required to make at least one of each type
    int min_required = 0;
    for(int i = 0; i < N; ++i) {
        min_required += m[i];
    }
    
    // Subtract the minimum required from the total Moto available
    X -= min_required;
    
    // Now, we have X Moto left to distribute among the doughnuts
    // We want to maximize the number of doughnuts we can make
    // Start with the smallest requirement and try to make as many as possible
    int max_doughnuts = N; // We already have one of each type
    
    for(int i = 0; i < N; ++i) {
        int additional = X / m[i];
        max_doughnuts += additional;
        X -= additional * m[i];
    }
    
    std::cout << max_doughnuts << std::endl;
    
    return 0;
}
