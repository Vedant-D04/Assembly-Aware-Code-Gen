#include <iostream>
#include <vector>
#include <bitset>

int main() {
    int N, M;
    std::cin >> N >> M;

    std::vector<std::bitset<32>> likes(N);
    for (int i = 0; i < N; ++i) {
        int K;
        std::cin >> K;
        for (int j = 0; j < K; ++j) {
            int food;
            std::cin >> food;
            likes[i].set(food - 1);
        }
    }

    std::bitset<32> common = likes[0];
    for (int i = 1; i < N; ++i) {
        common &= likes[i];
    }

    std::cout << common.count() << std::endl;

    return 0;
}
