#include <iostream>
#include <vector>

int main() {
    int N;
    long long T;
    std::cin >> N >> T;
    
    std::vector<long long> times(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> times[i];
    }
    
    long long total_time = 0;
    long long current_end = 0;
    
    for (const auto& time : times) {
        if (time >= current_end) {
            total_time += T;
            current_end = time + T;
        } else {
            long long overlap = current_end - time;
            total_time += T - overlap;
            current_end += T - overlap;
        }
    }
    
    std::cout << total_time << std::endl;
    
    return 0;
}
