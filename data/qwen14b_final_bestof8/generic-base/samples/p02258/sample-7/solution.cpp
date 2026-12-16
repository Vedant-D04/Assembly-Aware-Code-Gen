#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> rates(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> rates[i];
    }

    int min_rate = rates[0];
    int max_profit = -1;

    for (int i = 1; i < n; ++i) {
        int current_rate = rates[i];
        int profit = current_rate - min_rate;
        if (profit > max_profit) {
            max_profit = profit;
        }
        if (current_rate < min_rate) {
            min_rate = current_rate;
        }
    }

    std::cout << max_profit << '\n';
    return 0;
}
