#include <iostream>
#include <vector>
#include <set>

int main() {
    int N, M;
    std::cin >> N >> M;

    std::vector<std::set<int>> preferences(N);
    for (int i = 0; i < N; ++i) {
        int K;
        std::cin >> K;
        for (int j = 0; j < K; ++j) {
            int food;
            std::cin >> food;
            preferences[i].insert(food);
        }
    }

    std::set<int> common_foods = preferences[0];
    for (int i = 1; i < N; ++i) {
        std::set<int> intersection;
        std::set_intersection(preferences[i].begin(), preferences[i].end(),
                              common_foods.begin(), common_foods.end(),
                              std::inserter(intersection, intersection.begin()));
        common_foods = intersection;
    }

    std::cout << common_foods.size() << std::endl;

    return 0;
}
