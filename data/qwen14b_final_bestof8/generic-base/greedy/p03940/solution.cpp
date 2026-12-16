#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    long long E, T;
    std::cin >> N >> E >> T;
    
    std::vector<long long> x(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> x[i];
    }
    
    long long total_time = 0;
    for (int i = 0; i < N; ++i) {
        // Move to the bear
        total_time += x[i] - (i == 0 ? 0 : x[i-1]);
        // Wait for the coin
        total_time += T;
        // Pick up the coin
        // No additional time needed for picking up the coin
    }
    
    // Move to the exit
    total_time += E - x[N-1];
    
    std::cout << total_time << std::endl;
    
    return 0;
}
