#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, X;
    std::cin >> N >> X;

    std::vector<int> m(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> m[i];
    }

    // Sort the doughnut weights in descending order
    std::sort(m.begin(), m.end(), std::greater<int>());

    int max_doughnuts = 0;
    int remaining_moto = X;

    for (int i = 0; i < N && remaining_moto >= m[i]; ++i) {
        max_doughnuts++;
        remaining_moto -= m[i];
    }

    std::cout << max_doughnuts << std::endl;

    return 0;
}
