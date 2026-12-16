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
    
    long long max_time = 0;
    for (int i = 0; i < N; ++i) {
        long long current_time = std::max(max_time, bears[i]) + T;
        max_time = std::max(max_time, current_time);
    }
    
    max_time += E;
    
    std::cout << max_time << std::endl;
    
    return 0;
}
