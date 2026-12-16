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
    
    // Calculate the minimum amount of Moto needed to make one of each type
    int min_needed = 0;
    for (int i = 0; i < N; ++i) {
        min_needed += m[i];
    }
    
    // Subtract the minimum needed from the total Moto
    X -= min_needed;
    
    // Sort the doughnut requirements in ascending order
    std::sort(m.begin(), m.end());
    
    // Greedily add more doughnuts of the least required type
    int total_doughnuts = N; // Start with one of each type
    for (int i = 0; i < N && X >= m[0]; ++i) {
        int additional = X / m[0];
        total_doughnuts += additional;
        X -= additional * m[0];
    }
    
    std::cout << total_doughnuts << std::endl;
    
    return 0;
}
