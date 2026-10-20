#include <iostream>
#include <vector>
#include <numeric>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> piles(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> piles[i];
    }

    // Calculate the XOR of all pile sizes
    int xor_sum = std::accumulate(piles.begin(), piles.end(), 0, std::bit_xor<int>());

    if (xor_sum == 0) {
        // If the XOR of all pile sizes is 0, the cheater cannot win
        std::cout << -1 << std::endl;
    } else {
        // The cheater needs to eat stones such that the XOR of the remaining piles is 0
        int min_stones_to_eat = 0;
        for (int i = 0; i < N; ++i) {
            if ((xor_sum ^ piles[i]) < piles[i]) {
                min_stones_to_eat += piles[i] - (xor_sum ^ piles[i]);
            }
        }
        std::cout << min_stones_to_eat << std::endl;
    }

    return 0;
}
