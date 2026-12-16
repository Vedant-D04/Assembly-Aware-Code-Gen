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

    // Sort the array while keeping track of the swaps
    long long min_cost = 0;
    for (int i = 0; i < n; ++i) {
        // Find the minimum element in the unsorted portion
        auto min_it = std::min_element(w.begin() + i, w.end());
        int min_index = std::distance(w.begin(), min_it);

        // Add the cost of swapping the current element with the minimum element
        min_cost += w[i] + *min_it;

        // Swap the elements
        std::swap(w[i], *min_it);
    }

    std::cout << min_cost << std::endl;
    return 0;
}
