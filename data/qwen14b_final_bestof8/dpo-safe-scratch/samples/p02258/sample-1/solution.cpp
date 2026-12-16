#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> rates(n);
    for (auto &rate : rates) {
        std::cin >> rate;
    }

    long long min_rate = rates[0];
    long long max_profit = -1;

    for (size_t i = 1; i < n; ++i) {
        if (rates[i] > min_rate) {
            max_profit = std::max(max_profit, rates[i] - min_rate);
        } else {
            min_rate = std::min(min_rate, rates[i]);
        }
    }

    std::cout << max_profit << std::endl;

    return 0;
}
