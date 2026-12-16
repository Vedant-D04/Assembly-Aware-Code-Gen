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

    long long total_time = 0;
    long long current_start = 0;

    for (int i = 0; i < N; ++i) {
        if (times[i] >= current_start + T) {
            // If the next time is beyond the current emission period, add the full duration
            total_time += T;
            current_start = times[i];
        } else {
            // Otherwise, extend the current emission period
            current_start = times[i];
        }
    }

    // Add the final emission period
    total_time += T;

    std::cout << total_time << std::endl;

    return 0;
}
