#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> V(N), C(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> V[i];
    }
    for (int i = 0; i < N; ++i) {
        std::cin >> C[i];
    }

    int max_diff = 0;
    // Iterate over all subsets
    for (int mask = 0; mask < (1 << N); ++mask) {
        int sum_X = 0, sum_Y = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                sum_X += V[i];
                sum_Y += C[i];
            }
        }
        max_diff = std::max(max_diff, sum_X - sum_Y);
    }

    std::cout << max_diff << std::endl;
    return 0;
}
