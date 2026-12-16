#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, C, K;
    std::cin >> N >> C >> K;

    std::vector<int> T(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> T[i];
    }

    // Sort the arrival times
    std::sort(T.begin(), T.end());

    int bus_count = 0;
    int current_bus_capacity = 0;
    int last_departure_time = 0;

    for (int i = 0; i < N; ++i) {
        if (current_bus_capacity == C || T[i] > last_departure_time + K) {
            // We need a new bus
            ++bus_count;
            current_bus_capacity = 1;
            last_departure_time = T[i] + K;
        } else {
            // Add this passenger to the current bus
            ++current_bus_capacity;
        }
    }

    std::cout << bus_count << std::endl;
    return 0;
}
