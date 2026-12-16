#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;

    std::vector<int> prices(N);
    for (int &price : prices) {
        std::cin >> price;
    }

    std::sort(prices.begin(), prices.end());

    int total = 0;
    for (int i = 0; i < N; ++i) {
        if (i == N - 1) {
            total += prices[i] / 2;
        } else {
            total += prices[i];
        }
    }

    std::cout << total << '\n';

    return 0;
}
