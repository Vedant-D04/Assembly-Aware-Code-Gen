#include <iostream>
#include <vector>

int main() {
    int N;
    long long E, T;
    std::cin >> N >> E >> T;
    
    std::vector<long long> bear_positions(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> bear_positions[i];
    }
    
    long long current_position = 0;
    long long total_time = 0;
    
    for (int i = 0; i < N; ++i) {
        // Distance to the bear
        long long distance = bear_positions[i] - current_position;
        total_time += distance;
        
        // Wait for T seconds to get the coin
        total_time += T;
        
        // Update current position
        current_position = bear_positions[i];
    }
    
    // Move to the exit
    total_time += E - current_position;
    
    std::cout << total_time << std::endl;
    
    return 0;
}
