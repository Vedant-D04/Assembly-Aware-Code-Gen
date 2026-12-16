#include <iostream>
#include <vector>
#include <numeric>

int main() {
    while (true) {
        int N, K;
        std::cin >> N >> K;
        if (N == 0 && K == 0) break;

        std::vector<int> S(K);
        for (int i = 0; i < K; ++i) {
            std::cin >> S[i];
        }

        std::vector<std::vector<int>> B(N, std::vector<int>(K));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                std::cin >> B[i][j];
            }
        }

        bool possible = true;
        for (int j = 0; j < K; ++j) {
            int total_needed = 0;
            for (int i = 0; i < N; ++i) {
                total_needed += B[i][j];
            }
            if (total_needed > S[j]) {
                possible = false;
                break;
            }
        }

        std::cout << (possible ? "Yes" : "No") << std::endl;
    }
    return 0;
}
