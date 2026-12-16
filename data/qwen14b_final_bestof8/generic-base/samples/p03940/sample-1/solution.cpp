#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    long long E, T;
    std::cin >> N >> E >> T;

    std::vector<long long> x(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> x[i];
    }

    long long total_time = 0;

    // Time to move to the first bear
    total_time += x[0];

    // Time to give candy to each bear and wait for the coin
    for (int i = 0; i < N; ++i) {
        total_time += T;  // Wait for the coin
        if (i < N - 1) {
            total_time += x[i + 1] - x[i];  // Move to the next bear
        }
    }

    // Time to move from the last bear to the exit
    total_time += E - x[N - 1];

    std::cout << total_time << std::endl;

    return 0;
}
