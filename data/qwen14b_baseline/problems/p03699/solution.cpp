#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> scores(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> scores[i];
    }

    // Calculate the total sum of all scores
    int total_sum = 0;
    for (int score : scores) {
        total_sum += score;
    }

    // If the total sum is not a multiple of 10, it's the maximum possible grade
    if (total_sum % 10 != 0) {
        std::cout << total_sum << std::endl;
        return 0;
    }

    // If the total sum is a multiple of 10, we need to find the maximum subset sum that is not a multiple of 10
    int max_grade = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        int current_sum = 0;
        for (int j = 0; j < N; ++j) {
            if (mask & (1 << j)) {
                current_sum += scores[j];
            }
        }
        if (current_sum % 10 != 0 && current_sum > max_grade) {
            max_grade = current_sum;
        }
    }

    std::cout << max_grade << std::endl;
    return 0;
}
