#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

int main() {
    int N, M;
    std::cin >> N >> M;

    std::vector<std::unordered_set<int>> preferences(N);
    for (int i = 0; i < N; ++i) {
        int K;
        std::cin >> K;
        for (int j = 0; j < K; ++j) {
            int food;
            std::cin >> food;
            preferences[i].insert(food);
        }
    }

    // Initialize the set with the first person's preferences
    std::unordered_set<int> common(preferences[0].begin(), preferences[0].end());

    // Intersect with each subsequent person's preferences
    for (int i = 1; i < N; ++i) {
        std::unordered_set<int> intersection;
        for (int food : common) {
            if (preferences[i].count(food)) {
                intersection.insert(food);
            }
        }
        common = std::move(intersection);
    }

    std::cout << common.size() << std::endl;

    return 0;
}
