#include <iostream>
#include <vector>

int main() {
    int N, E, T;
    std::cin >> N >> E >> T;
    
    std::vector<int> bears(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> bears[i];
    }
    
    long long total_time = 0;
    for (int i = 0; i < N; ++i) {
        // Move to the i-th bear
        total_time += bears[i];
        // Wait for the coin
        total_time += T;
        // Move to the next bear or exit
        if (i == N - 1) {
            total_time += E - bears[i];
        } else {
            total_time += bears[i + 1] - bears[i];
        }
    }
    
    std::cout << total_time << std::endl;
    return 0;
}
