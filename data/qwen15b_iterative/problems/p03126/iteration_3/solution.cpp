#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    int N, M;
    std::cin >> N >> M;

    std::unordered_map<int, std::unordered_set<int>> food_likes;
    for (int i = 0; i < N; ++i) {
        int K;
        std::cin >> K;
        std::vector<int> foods(K);
        for (int j = 0; j < K; ++j) {
            std::cin >> foods[j];
            food_likes[foods[j]].insert(i);
        }
    }

    int count = 0;
    for (const auto& [_, likes] : food_likes) {
        if (likes.size() == N) {
            ++count;
        }
    }

    std::cout << count << std::endl;

    return 0;
}
