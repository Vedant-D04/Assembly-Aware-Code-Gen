#include <iostream>
#include <vector>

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
        // Time to reach the i-th bear
        total_time += x[i];
        
        // Time to wait for the coin after giving the candy
        total_time += T;
        
        // Time to collect the coin and move to the next bear or the exit
        if (i == N - 1) {
            // Last bear, move directly to the exit
            total_time += E - x[i];
        } else {
            // Move to the next bear
            total_time += x[i + 1] - x[i];
        }
    }
    
    std::cout << total_time << std::endl;
    
    return 0;
}
