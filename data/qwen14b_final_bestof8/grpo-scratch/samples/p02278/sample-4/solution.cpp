#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> w(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> w[i];
    }

    long long total_cost = 0;

    // Sort the array to get the target positions
    std::vector<int> sorted_w = w;
    std::sort(sorted_w.begin(), sorted_w.end());

    // Create a mapping from value to its target position
    std::vector<int> target_position(n);
    for (int i = 0; i < n; ++i) {
        target_position[sorted_w[i]] = i;
    }

    // Use a boolean vector to track if an element is already sorted
    std::vector<bool> is_sorted(n, false);

    for (int i = 0; i < n; ++i) {
        if (is_sorted[i]) continue;

        int current_pos = i;
        while (!is_sorted[current_pos]) {
            int target_pos = target_position[w[current_pos]];
            if (current_pos == target_pos) {
                is_sorted[current_pos] = true;
            } else {
                total_cost += w[current_pos] + w[target_pos];
                std::swap(w[current_pos], w[target_pos]);
                is_sorted[target_pos] = true;
                current_pos = target_pos;
            }
        }
    }

    std::cout << total_cost << std::endl;
    return 0;
}
