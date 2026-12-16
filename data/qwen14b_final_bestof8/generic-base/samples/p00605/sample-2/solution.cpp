#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, K;
    while (std::cin >> N >> K && (N != 0 || K != 0)) {
        std::vector<int> blood(K);
        for (int i = 0; i < K; ++i) {
            std::cin >> blood[i];
        }

        std::vector<std::vector<int>> requirements(N, std::vector<int>(K));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                std::cin >> requirements[i][j];
            }
        }

        bool can_satisfy = true;
        for (int i = 0; i < N; ++i) {
            std::vector<int> needed(K);
            for (int j = 0; j < K; ++j) {
                needed[j] = requirements[i][j];
            }

            std::sort(blood.begin(), blood.end(), std::greater<int>());
            std::sort(needed.begin(), needed.end(), std::greater<int>());

            for (int j = 0; j < K; ++j) {
                if (needed[j] > blood[j]) {
                    can_satisfy = false;
                    break;
                }
            }

            if (!can_satisfy) {
                break;
            }
        }

        std::cout << (can_satisfy ? "Yes\n" : "No\n");
    }

    return 0;
}
