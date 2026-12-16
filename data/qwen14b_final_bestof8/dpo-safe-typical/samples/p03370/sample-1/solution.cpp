#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    size_t N;
    int X;
    std::cin >> N >> X;

    std::vector<int> needs(N);
    for(auto &e : needs)
        std::cin >> e;

    int total_needed = 0;
    for(int need : needs)
        total_needed += need;

    int remaining = X - total_needed;
    int min_need = *std::min_element(needs.begin(), needs.end());

    std::cout << N + (remaining / min_need) << '\n';

    return 0;
}
