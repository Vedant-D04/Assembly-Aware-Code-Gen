#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    long long L, N;
    std::cin >> L >> N;
    std::vector<long long> X(N);
    for(auto &x : X) std::cin >> x;

    // Add virtual trees at 0 and L to simplify the calculation
    X.push_back(0);
    X.push_back(L);
    std::sort(X.begin(), X.end());

    long long max_distance = 0;
    for(int i = 0; i < N + 2; ++i) {
        // Calculate distances in both directions
        long long ccw = X[i + 1] - X[i];
        long long cw = L - (X[i + 1] - X[i]);
        max_distance += std::max(ccw, cw);
    }

    std::cout << max_distance << std::endl;
    return 0;
}
