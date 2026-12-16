#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    long long T;
    std::cin >> N >> T;
    
    std::vector<long long> times(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> times[i];
    }
    
    long long total_time = T;
    for (int i = 1; i < N; ++i) {
        long long gap = times[i] - times[i - 1];
        total_time += std::min(gap, T);
    }
    
    std::cout << total_time << std::endl;
    return 0;
}
