#include <iostream>
#include <vector>

int main() {
    int N, M;
    std::cin >> N >> M;

    std::vector<std::vector<int>> food_likes(N, std::vector<int>(M));

    for (int i = 0; i < N; ++i) {
        int K;
        std::cin >> K;
        for (int j = 0; j < K; ++j) {
            std::cin >> food_likes[i][j];
        }
    }

    int common_likes = 0;
    for (int j = 0; j < M; ++j) {
        bool found = true;
        for (int i = 0; i < N && found; ++i) {
            if (!std::count(food_likes[i].begin(), food_likes[i].end(), j)) {
                found = false;
            }
        }
        if (found) {
            ++common_likes;
        }
    }

    std::cout << common_likes << std::endl;

    return 0;
}
