#include <iostream>
#include <vector>

int main() {
    int N;
    std::cin >> N;

    std::vector<int> prices(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> prices[i];
    }

    // Find the maximum price
    int max_price = *std::max_element(prices.begin(), prices.end());

    // Calculate the total amount
    int total_amount = max_price / 2 + std::accumulate(prices.begin(), prices.end(), 0);

    std::cout << total_amount << std::endl;

    return 0;
}
