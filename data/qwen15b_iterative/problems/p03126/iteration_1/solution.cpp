#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    int N, M;
    std::cin >> N >> M;

    std::vector<std::unordered_map<int, int>> food_likes(N);
    for (int i = 0; i < N; ++i) {
        int K;
        std::cin >> K;
        std::vector<int> foods(K);
        for (int j = 0; j < K; ++j) {
            std::cin >> foods[j];
        }
        for (int food : foods) {
            food_likes[i][food]++;
        }
    }

    int count = 0;
    for (int i = 0; i < M; ++i) {
        bool found = true;
        for (const auto& likes : food_likes) {
            if (likes.find(i) == likes.end()) {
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
