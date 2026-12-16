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
    
    // Calculate the total amount to be paid
    int total = 0;
    for (int i = 0; i < N; ++i) {
        if (i == 0) {
            // Apply the discount to the highest price
            total += prices[i] / 2;
        } else {
            total += prices[i];
        }
    }
    
    // Output the total amount
    std::cout << total << std::endl;
    
    return 0;
}
