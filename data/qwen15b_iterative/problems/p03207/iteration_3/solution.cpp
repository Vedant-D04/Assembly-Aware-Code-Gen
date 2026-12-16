#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;

    std::vector<int> prices(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> prices[i];
    }

    // Sort the prices in descending order
    std::sort(prices.rbegin(), prices.rend());

    // Calculate the total amount
    int total_amount = 0;
    for (int i = 0; i < N; ++i) {
        if (i == 0 || prices[i] != prices[i - 1]) {
            total_amount += prices[i];
        }
    }

    std::cout << total_amount << std::endl;

    return 0;
}
