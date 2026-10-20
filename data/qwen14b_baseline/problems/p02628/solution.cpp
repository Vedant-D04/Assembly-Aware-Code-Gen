#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, K;
    std::cin >> N >> K;
    
    std::vector<int> prices(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> prices[i];
    }
    
    // Sort the prices in ascending order
    std::sort(prices.begin(), prices.end());
    
    // The minimum possible total price is the sum of the first K prices
    int min_price = 0;
    for (int i = 0; i < K; ++i) {
        min_price += prices[i];
    }
    
    std::cout << min_price << std::endl;
    
    return 0;
}
