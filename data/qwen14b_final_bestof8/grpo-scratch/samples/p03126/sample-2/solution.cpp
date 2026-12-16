#include <iostream>
#include <vector>
#include <set>

int main() {
    int N, M;
    std::cin >> N >> M;

    std::vector<std::set<int>> likes(N);
    for (int i = 0; i < N; ++i) {
        int K;
        std::cin >> K;
        for (int j = 0; j < K; ++j) {
            int food;
            std::cin >> food;
            likes[i].insert(food);
        }
    }

    std::set<int> common_likes = likes[0];
    for (int i = 1; i < N; ++i) {
        std::set<int> new_common_likes;
        for (int food : common_likes) {
            if (likes[i].find(food) != likes[i].end()) {
                new_common_likes.insert(food);
            }
        }
        common_likes = new_common_likes;
    }

    std::cout << common_likes.size() << std::endl;

    return 0;
}
