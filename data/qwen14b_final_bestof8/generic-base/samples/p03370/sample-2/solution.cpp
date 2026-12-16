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
    
    // Sort the array to facilitate the process of making at least one of each type
    std::sort(m.begin(), m.end());
    
    // Subtract the minimum amount needed to make at least one of each type
    int initial_cost = 0;
    for (int i = 0; i < N; ++i) {
        initial_cost += m[i];
    }
    
    X -= initial_cost;
    
    // Now, we have X grams left to use optimally
    int max_doughnuts = N; // Start with the minimum requirement of N doughnuts
    
    // Try to add more doughnuts of the cheapest type
    int min_m = m[0];
    while (X >= min_m) {
        X -= min_m;
        ++max_doughnuts;
    }
    
    std::cout << max_doughnuts << std::endl;
    
    return 0;
}
