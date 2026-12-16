#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> prices(N);
    for(auto &price : prices) std::cin >> price;

    // Find the maximum price
    int max_price = *std::max_element(prices.begin(), prices.end());

    // Calculate the total cost
    int total_cost = 0;
    for(const auto &price : prices) {
        if(price == max_price) {
            total_cost += max_price / 2;
        } else {
            total_cost += price;
        }
    }

    std::cout << total_cost << std::endl;
    return 0;
}
