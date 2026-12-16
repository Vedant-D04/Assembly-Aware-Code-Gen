#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    size_t n;
    int x;
    std::cin >> n >> x;

    std::vector<int> needs(n);
    int sum = 0;
    int min_need = INT_MAX;
    for (size_t i = 0; i < n; ++i) {
        std::cin >> needs[i];
        sum += needs[i];
        min_need = std::min(min_need, needs[i]);
    }

    int remaining = x - sum;
    int additional_doughnuts = remaining / min_need;
    std::cout << n + additional_doughnuts << '\n';

    return 0;
}
