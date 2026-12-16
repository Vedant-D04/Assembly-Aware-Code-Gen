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
    
    // First, make at least one of each type
    int total_used = 0;
    for (int i = 0; i < N; ++i) {
        total_used += m[i];
    }
    
    // Remaining Moto after making at least one of each type
    int remaining_moto = X - total_used;
    
    // Now, we can make additional doughnuts of the cheapest type
    int max_doughnuts = N; // At least one of each type
    int min_cost = m[0]; // The cost of the cheapest doughnut
    
    // Calculate how many more doughnuts we can make with the remaining Moto
    max_doughnuts += remaining_moto / min_cost;
    
    std::cout << max_doughnuts << std::endl;
    
    return 0;
}
