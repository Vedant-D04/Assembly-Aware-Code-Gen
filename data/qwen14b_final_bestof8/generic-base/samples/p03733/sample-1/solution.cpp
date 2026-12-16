#include <iostream>
#include <vector>

int main() {
    int N;
    long long T;
    std::cin >> N >> T;
    std::vector<long long> t(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> t[i];
    }

    long long total_time = 0;
    for (int i = 0; i < N; ++i) {
        if (i == 0 || t[i] >= t[i-1] + T) {
            total_time += T;
        } else {
            total_time += t[i] - t[i-1];
        }
    }

    std::cout << total_time << std::endl;
    return 0;
}
