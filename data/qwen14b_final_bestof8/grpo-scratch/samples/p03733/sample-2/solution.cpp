#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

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
            total_time += T;
            current_start = times[i];
        } else if (times[i] > current_start) {
            total_time += times[i] - current_start;
            current_start = times[i];
        }
    }

    total_time += T;

    std::cout << total_time << '\n';

    return 0;
}
