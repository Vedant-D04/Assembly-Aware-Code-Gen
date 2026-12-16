#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;

    std::vector<long long> prices(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> prices[i];
    }

    long long max_profit = 0;
    long long min_price = prices[0];

    for (int i = 1; i < n; ++i) {
        if (prices[i] < min_price) {
            min_price = prices[i];
        }
        long long profit = prices[i] - min_price;
        if (profit > max_profit) {
            max_profit = profit;
        }
    }

    std::cout << max_profit << std::endl;

    return 0;
}
