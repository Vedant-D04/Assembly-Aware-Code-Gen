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
    
    // Sort prices in descending order
    std::sort(prices.begin(), prices.end(), std::greater<int>());
    
    // Calculate the total amount with the discount on the highest price item
    int total = 0;
    for (int i = 0; i < N; ++i) {
        if (i == 0) {
            total += prices[i] / 2; // Discounted price
        } else {
            total += prices[i]; // Regular price
        }
    }
    
    std::cout << total << std::endl;
    
    return 0;
}
