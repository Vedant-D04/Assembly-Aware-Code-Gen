#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, C, K;
    std::cin >> N >> C >> K;

    std::vector<int> T(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> T[i];
    }

    std::sort(T.begin(), T.end());

    double last_departure = 0.0;
    int buses = 0;
    int passengers_in_bus = 0;

    for (int i = 0; i < N; ++i) {
        if (passengers_in_bus == 0 || T[i] > last_departure + K) {
            last_departure = T[i] + K - 0.1; // To ensure it's within the window
            buses++;
            passengers_in_bus = C - 1;
        } else {
            passengers_in_bus--;
        }
    }

    std::cout << buses << '\n';

    return 0;
}
