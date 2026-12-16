#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, E, T;
    std::cin >> N >> E >> T;

    std::vector<int> bears(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> bears[i];
    }

    long long min_time = 0;
    for (int i = 0; i < N; ++i) {
        // Time to reach the i-th bear
        min_time += bears[i];

        // Time to collect the coin after giving the candy
        min_time += T;

        // Move back to the previous bear's position (or start if i == 0)
        if (i > 0) {
            min_time += bears[i] - bears[i - 1];
        }
    }

    // Move to the exit after the last bear
    min_time += E - bears[N - 1];

    std::cout << min_time << std::endl;
    return 0;
}
