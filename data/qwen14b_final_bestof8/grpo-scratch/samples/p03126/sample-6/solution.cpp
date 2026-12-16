#include <iostream>
#include <vector>
#include <unordered_set>

int main() {
    int N, M;
    std::cin >> N >> M;

    // Create a set to store the foods liked by all people
    std::unordered_set<int> commonFoods;
    for (int i = 1; i <= M; ++i) {
        commonFoods.insert(i);
    }

    // Process each person's preferences
    for (int i = 0; i < N; ++i) {
        int K;
        std::cin >> K;
        std::unordered_set<int> currentPersonFoods;
        for (int j = 0; j < K; ++j) {
            int food;
            std::cin >> food;
            currentPersonFoods.insert(food);
        }
        // Retain only the foods that are common with the current person's likes
        std::unordered_set<int> intersection;
        for (const int& food : commonFoods) {
            if (currentPersonFoods.find(food) != currentPersonFoods.end()) {
                intersection.insert(food);
            }
        }
        commonFoods = intersection;
    }

    // Output the number of foods liked by all people
    std::cout << commonFoods.size() << std::endl;

    return 0;
}
