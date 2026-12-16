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
    int total = 0;
    for (int i = 0; i < N; ++i) {
        if (i == 0) {
            total += prices[i] / 2;
        } else {
            total += prices[i];
        }
    }
    
    std::cout << total << std::endl;
    return 0;
}
