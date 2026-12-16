#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, X;
    std::cin >> N >> X;
    
    std::vector<int> m(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> m[i];
    }
    
    // Sort the doughnut requirements in ascending order
    std::sort(m.begin(), m.end());
    
    // Calculate the minimum Moto needed to make one of each type
    int min_needed = 0;
    for (int i = 0; i < N; ++i) {
        min_needed += m[i];
    }
    
    // Subtract the minimum needed from the total Moto
    X -= min_needed;
    
    // Now we can make additional doughnuts with the remaining Moto
    // We start with the smallest doughnut requirement and make as many as possible
    int max_doughnuts = N; // One of each type
    for (int i = 0; i < N; ++i) {
        max_doughnuts += X / m[i];
        X %= m[i];
    }
    
    std::cout << max_doughnuts << std::endl;
    
    return 0;
}
