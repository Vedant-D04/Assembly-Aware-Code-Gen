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

    // Find the maximum price
    int max_price = *std::max_element(prices.begin(), prices.end());

    // Calculate the total amount
    int total_amount = 0;
    for (int i = 0; i < N; ++i) {
        if (prices[i] == max_price) {
            total_amount += max_price / 2;
        } else {
            total_amount += prices[i];
        }
    }

    std::cout << total_amount << std::endl;

    return 0;
}
