#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

int main() {
    int N, M;
    std::cin >> N >> M;

    std::vector<std::set<int>> preferences(N);
    for (int i = 0; i < N; ++i) {
        int K;
        std::cin >> K;
        preferences[i].resize(K);
        for (int j = 0; j < K; ++j) {
            std::cin >> preferences[i][j];
        }
    }

    std::set<int> common(preferences[0].begin(), preferences[0].end());
    for (int i = 1; i < N; ++i) {
        std::set<int> intersection;
        std::set_intersection(common.begin(), common.end(),
                              preferences[i].begin(), preferences[i].end(),
                              std::inserter(intersection, intersection.begin()));
        common = std::move(intersection);
    }

    std::cout << common.size() << std::endl;

    return 0;
}
