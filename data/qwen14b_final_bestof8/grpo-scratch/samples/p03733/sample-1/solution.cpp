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
    
    for (int i = 0; i < N; ++i) {
        if (times[i] >= current_end) {
            // If the next person presses the switch after the current shower ends,
            // start a new shower.
            total_time += T;
            current_end = times[i] + T;
        } else {
            // If the next person presses the switch while the current shower is still on,
            // extend the current shower.
            if (times[i] + T > current_end) {
                total_time += times[i] + T - current_end;
                current_end = times[i] + T;
            }
        }
    }
    
    std::cout << total_time << std::endl;
    return 0;
}
