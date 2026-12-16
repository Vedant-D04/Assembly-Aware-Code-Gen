#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    long long max_profit = -1;
    long long min_rate = LLONG_MAX;

    for (int i = 0; i < n; ++i) {
        long long rate;
        std::cin >> rate;

        if (rate < min_rate) {
            min_rate = rate;
        } else {
            max_profit = std::max(max_profit, rate - min_rate);
        }
    }

    std::cout << max_profit << '\n';

    return 0;
}
