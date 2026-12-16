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
    
    for (int i = 1; i < n; ++i) {
        if (rates[i] > min_rate) {
            max_profit = std::max(max_profit, rates[i] - min_rate);
        } else {
            min_rate = std::min(min_rate, rates[i]);
        }
    }
    
    std::cout << max_profit << std::endl;
    
    return 0;
}
