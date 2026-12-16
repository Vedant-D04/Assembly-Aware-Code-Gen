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

    std::set<int> common(preferences[0]);
    for (const auto& pref : preferences) {
        std::set<int> intersection;
        std::set_intersection(common.begin(), common.end(),
                              pref.begin(), pref.end(),
                              std::inserter(intersection, intersection.begin()));
        common = std::move(intersection);
    }

    std::cout << common.size() << std::endl;

    return 0;
}
