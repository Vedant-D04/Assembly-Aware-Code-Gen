#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    
    std::vector<long long> rates(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> rates[i];
    }
    
    long long min_rate = rates[0];
    long long max_profit = -1;
    
    for (int j = 1; j < n; ++j) {
        max_profit = std::max(max_profit, rates[j] - min_rate);
        min_rate = std::min(min_rate, rates[j]);
    }
    
    std::cout << max_profit << std::endl;
    
    return 0;
}
