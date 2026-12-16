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
    std::sort(prices.begin(), prices.end(), std::greater<int>());
    
    // Calculate the total cost with the discount on the most expensive item
    int total_cost = 0;
    for (int i = 0; i < N; ++i) {
        if (i == 0) {
            total_cost += prices[i] / 2; // Apply discount to the most expensive item
        } else {
            total_cost += prices[i]; // Add the regular price of the other items
        }
    }
    
    std::cout << total_cost << std::endl;
    
    return 0;
}
