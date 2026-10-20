#include <iostream>
#include <algorithm>

int main() {
    long long N, A, B, C, D, E;
    std::cin >> N >> A >> B >> C >> D >> E;

    long long time = 0;
    while (N > 0) {
        // Calculate the number of people that can travel in the current minute
        long long train = std::min(N, A);
        long long bus = std::min(N - train, B);
        long long taxi = std::min(N - train - bus, C);
        long long airplane = std::min(N - train - bus - taxi, D);
        long long ship = std::min(N - train - bus - taxi - airplane, E);

        // Update the number of people left
        N -= (train + bus + taxi + airplane + ship);

        // Increment the time
        ++time;
    }

    std::cout << time << std::endl;
    return 0;
}
