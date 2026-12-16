#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    std::vector<int> rates(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> rates[i];
    }

    int min_rate = rates[0];
    int max_profit = -1;

    for (int i = 1; i < n; ++i) {
        if (rates[i] < min_rate) {
            min_rate = rates[i];
        } else {
            max_profit = std::max(max_profit, rates[i] - min_rate);
        }
    }

    std::cout << max_profit << '\n';

    return 0;
}
