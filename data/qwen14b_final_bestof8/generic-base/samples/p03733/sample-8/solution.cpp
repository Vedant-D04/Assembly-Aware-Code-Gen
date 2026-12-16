#include <iostream>
#include <vector>

int main() {
    int N;
    long long T;
    std::cin >> N >> T;
    std::vector<long long> times(N);
    for (auto &t : times) std::cin >> t;

    long long total_time = 0;
    long long last_end = 0;

    for (const auto &time : times) {
        if (time >= last_end) {
            total_time += T;
            last_end = time + T;
        } else {
            long long overlap = last_end - time;
            total_time += T - overlap;
            last_end += T - overlap;
        }
    }

    std::cout << total_time << std::endl;
    return 0;
}
