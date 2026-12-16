#include <iostream>
#include <vector>
#include <unordered_set>

int main() {
    int N, M;
    std::cin >> N >> M;

    std::vector<std::unordered_set<int>> food_likes(N);
    for (int i = 0; i < N; ++i) {
        int K;
        std::cin >> K;
        std::vector<int> foods(K);
        for (int j = 0; j < K; ++j) {
            std::cin >> foods[j];
        }
        food_likes[i] = std::unordered_set(foods.begin(), foods.end());
    }

    int count = 0;
    for (int i = 0; i < M; ++i) {
        bool found = true;
        for (const auto& likes : food_likes) {
            if (!likes.count(i)) {
                found = false;
                break;
            }
        }
        if (found) {
            ++count;
        }
    }

    std::cout << count << std::endl;

    return 0;
}
