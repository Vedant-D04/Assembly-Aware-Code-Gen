#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, K;
    while (std::cin >> N >> K) {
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
        for (int i = 0; i < N; ++i) {
            std::vector<int> needed(K);
            for (int j = 0; j < K; ++j) {
                needed[j] = B[i][j];
            }

            std::sort(needed.begin(), needed.end());
            std::sort(S.begin(), S.end());

            for (int j = 0; j < K; ++j) {
                if (needed[j] > S[j]) {
                    possible = false;
                    break;
                }
            }

            if (!possible) break;
        }

        std::cout << (possible ? "Yes\n" : "No\n");
    }

    return 0;
}
