#include <iostream>
#include <vector>

int main() {
    int N;
    std::cin >> N;

    std::vector<int> values(N);
    std::vector<int> costs(N);

    for (int i = 0; i < N; ++i) {
        std::cin >> values[i] >> costs[i];
    }

    int max_value = 0;

    // Iterate through all possible subsets of gems
    for (int mask = 0; mask < (1 << N); ++mask) {
        int selected_values = 0;
        int selected_costs = 0;

        // Calculate the sum of values and costs for the current subset
        for (int i = 0; i < N; ++i) {
            if ((mask & (1 << i)) != 0) {
                selected_values += values[i];
                selected_costs += costs[i];
            }
        }

        // Update the maximum value found so far
        max_value = std::max(max_value, selected_values - selected_costs);
    }

    std::cout << max_value << std::endl;

    return 0;
}
