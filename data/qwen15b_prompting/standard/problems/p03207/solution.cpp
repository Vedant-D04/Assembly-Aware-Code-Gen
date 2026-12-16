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
    int total_amount = 0;
    for (int price : prices) {
        if (price == max_price) {
            total_amount += price / 2;
        } else {
            total_amount += price;
        }
    }

    std::cout << total_amount << std::endl;

    return 0;
}
