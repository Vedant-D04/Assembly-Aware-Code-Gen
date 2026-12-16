#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, E, T;
    std::cin >> N >> E >> T;
    
    std::vector<int> bears(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> bears[i];
    }
    
    long long total_time = 0;
    
    // Calculate time to reach the first bear
    total_time += bears[0];
    
    // Calculate time to give candy to each bear and wait for the coin
    for (int i = 0; i < N; ++i) {
        total_time += T; // Wait for the coin
        if (i < N - 1) {
            total_time += bears[i + 1] - bears[i]; // Move to the next bear
        }
    }
    
    // Calculate time to reach the exit
    total_time += E - bears[N - 1];
    
    std::cout << total_time << std::endl;
    
    return 0;
}
