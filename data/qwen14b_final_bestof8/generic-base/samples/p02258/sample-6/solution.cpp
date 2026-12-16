#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> R(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> R[i];
    }

    int min_val = R[0];
    int max_profit = -1;

    for (int i = 1; i < n; ++i) {
        if (R[i] > min_val) {
            max_profit = std::max(max_profit, R[i] - min_val);
        } else {
            min_val = std::min(min_val, R[i]);
        }
    }

    std::cout << max_profit << std::endl;
    return 0;
}
