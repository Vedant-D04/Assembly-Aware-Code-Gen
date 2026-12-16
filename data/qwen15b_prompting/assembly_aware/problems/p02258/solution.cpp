#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;

    std::vector<int> prices(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> prices[i];
    }

    int max_profit = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            max_profit = std::max(max_profit, prices[j] - prices[i]);
        }
    }

    std::cout << max_profit << std::endl;

    return 0;
}
