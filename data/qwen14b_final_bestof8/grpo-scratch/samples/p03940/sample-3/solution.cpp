#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    long long E, T;
    std::cin >> N >> E >> T;
    
    std::vector<long long> bears(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> bears[i];
    }
    
    long long total_time = 0;
    long long current_position = 0;
    
    for (int i = 0; i < N; ++i) {
        // Move to the bear
        total_time += std::max(0LL, bears[i] - current_position);
        current_position = bears[i];
        
        // Wait for the coin
        total_time += T;
        
        // Collect the coin
        current_position = bears[i];
    }
    
    // Move to the exit
    total_time += std::max(0LL, E - current_position);
    
    std::cout << total_time << std::endl;
    
    return 0;
}
