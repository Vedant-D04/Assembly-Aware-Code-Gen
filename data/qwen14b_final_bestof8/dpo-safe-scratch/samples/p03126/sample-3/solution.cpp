#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, M;
    std::cin >> N >> M;

    std::vector<std::vector<int>> preferences(N);
    for (int i = 0; i < N; ++i) {
        int K;
        std::cin >> K;
        preferences[i].resize(K);
        for (int j = 0; j < K; ++j) {
            std::cin >> preferences[i][j];
        }
        // Sort and remove duplicates
        std::sort(preferences[i].begin(), preferences[i].end());
        preferences[i].erase(std::unique(preferences[i].begin(), preferences[i].end()), preferences[i].end());
    }

    // Initialize a vector to count how many people like each food
    std::vector<int> liked_by(M + 1, 0);

    // Count how many people like each food
    for (const auto& pref : preferences) {
        for (int food : pref) {
            liked_by[food]++;
        }
    }

    // Count how many foods are liked by all N people
    int count = 0;
    for (int i = 1; i <= M; ++i) {
        if (liked_by[i] == N) {
            count++;
        }
    }

    std::cout << count << std::endl;
    return 0;
}
