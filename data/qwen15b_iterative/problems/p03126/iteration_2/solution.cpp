#include <iostream>
#include <vector>
#include <unordered_set>

int main() {
    int N, M;
    std::cin >> N >> M;

    std::vector<std::unordered_set<int>> food_likes(M);
    for (int i = 0; i < N; ++i) {
        int K;
        std::cin >> K;
        std::vector<int> foods(K);
        for (int j = 0; j < K; ++j) {
            std::cin >> foods[j];
        }
        for (int food : foods) {
            food_likes[food].insert(i);
        }
    }

    int count = 0;
    for (int i = 0; i < M; ++i) {
        if (food_likes[i].size() == N) {
            ++count;
        }
    }

    std::cout << count << std::endl;

    return 0;
}
