#include <iostream>
#include <vector>

int main() {
    int N;
    long long E, T;
    std::cin >> N >> E >> T;

    std::vector<long long> x(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> x[i];
    }

    long long total_time = 0;

    // Travel to the first bear and wait for its coin
    total_time += x[0] + T;

    // Travel between bears and wait for their coins
    for (int i = 1; i < N; ++i) {
        total_time += (x[i] - x[i-1]) + T;
    }

    // Travel from the last bear to the exit
    total_time += E - x[N-1];

    std::cout << total_time << std::endl;

    return 0;
}
