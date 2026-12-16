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
    for (int i = 0; i < N; ++i) {
        if (i == 0) {
            total_time += T;
        } else {
            if (times[i] - times[i - 1] < T) {
                total_time += T - (times[i] - times[i - 1]);
            }
        }
    }

    std::cout << total_time << std::endl;
    return 0;
}
