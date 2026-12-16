#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    long long E, T;
    std::cin >> N >> E >> T;

    std::vector<long long> x(N);
    for(int i = 0; i < N; ++i){
        std::cin >> x[i];
    }

    long long total_time = 0;
    long long current_position = 0;

    for(int i = 0; i < N; ++i){
        // Move to the bear's position
        total_time += std::max(0LL, x[i] - current_position);
        current_position = x[i];

        // Wait for the coin
        total_time += T;

        // Move to the next bear's position or the exit
        if(i < N - 1){
            total_time += std::max(0LL, x[i + 1] - current_position);
            current_position = x[i + 1];
        }
    }

    // Move to the exit
    total_time += E - current_position;

    std::cout << total_time << '\n';
    return 0;
}
