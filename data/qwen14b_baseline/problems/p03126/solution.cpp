#include <iostream>
#include <vector>
#include <unordered_set>

int main() {
    int N, M;
    std::cin >> N >> M;

    std::vector<std::unordered_set<int>> likes(N);
    for (int i = 0; i < N; ++i) {
        int K;
        std::cin >> K;
        for (int j = 0; j < K; ++j) {
            int food;
            std::cin >> food;
            likes[i].insert(food);
        }
    }

    std::unordered_set<int> common_likes = likes[0];
    for (int i = 1; i < N; ++i) {
        std::unordered_set<int> new_common;
        for (int food : common_likes) {
            if (likes[i].find(food) != likes[i].end()) {
                new_common.insert(food);
            }
        }
        common_likes = new_common;
    }

    std::cout << common_likes.size() << std::endl;

    return 0;
}
