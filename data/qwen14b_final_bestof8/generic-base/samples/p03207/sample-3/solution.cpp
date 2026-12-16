#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    
    std::vector<int> prices(N);
    for (auto& p : prices) {
        std::cin >> p;
    }
    
    std::sort(prices.begin(), prices.end(), std::greater<int>());
    prices[0] /= 2;
    
    int total = 0;
    for (const auto& p : prices) {
        total += p;
    }
    
    std::cout << total << std::endl;
    
    return 0;
}
