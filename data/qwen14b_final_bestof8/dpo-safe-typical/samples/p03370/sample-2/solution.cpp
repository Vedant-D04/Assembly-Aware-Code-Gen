#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, X;
    std::cin >> N >> X;

    std::vector<int> needs(N);
    int min_need = INT_MAX;
    int total_need = 0;

    for (int i = 0; i < N; ++i) {
        std::cin >> needs[i];
        min_need = std::min(min_need, needs[i]);
        total_need += needs[i];
    }

    int remaining = X - total_need;
    int additional_doughnuts = remaining / min_need;

    std::cout << N + additional_doughnuts << '\n';

    return 0;
}
