#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, E, T;
    std::cin >> N >> E >> T;
    
    std::vector<int> x(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> x[i];
    }
    
    long long total_time = 0;
    
    // Calculate the time to give each bear a candy and wait for the coin
    for (int i = 0; i < N; ++i) {
        // Time to reach the bear
        total_time += x[i] - (i > 0 ? x[i-1] : 0);
        
        // Wait for the coin
        total_time += T;
    }
    
    // Move to the exit
    total_time += E - x[N-1];
    
    std::cout << total_time << std::endl;
    
    return 0;
}
