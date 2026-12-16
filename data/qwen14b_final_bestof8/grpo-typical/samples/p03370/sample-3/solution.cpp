#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    size_t N;
    int X;
    std::cin >> N >> X;

    std::vector<int> needs(N);
    for (auto &e : needs) {
        std::cin >> e;
    }

    int total_needed = std::accumulate(needs.begin(), needs.end(), 0);
    int remaining = X - total_needed;

    if (remaining < 0) {
        std::cout << 0 << '\n';
        return 0;
    }

    int min_need = *std::min_element(needs.begin(), needs.end());
    int additional_doughnuts = remaining / min_need;

    std::cout << N + additional_doughnuts << '\n';

    return 0;
}
