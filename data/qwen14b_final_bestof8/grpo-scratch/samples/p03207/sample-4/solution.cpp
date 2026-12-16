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
    
    // Calculate the total cost
    int total_cost = 0;
    for (int i = 0; i < N; ++i) {
        if (i == 0) {
            // Apply the discount to the first item (highest price)
            total_cost += prices[i] / 2;
        } else {
            total_cost += prices[i];
        }
    }
    
    std::cout << total_cost << std::endl;
    
    return 0;
}
