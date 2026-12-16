#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, C, K;
    std::cin >> N >> C >> K;
    std::vector<int> T(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> T[i];
    }
    std::sort(T.begin(), T.end());
    
    double buses = 0;
    for (int i = 0; i < N;) {
        double start = T[i++];
        while (i < N && T[i] <= start + K) {
            ++i;
        }
        buses += std::ceil(static_cast<double>(i - (i - C)) / C);
    }
    
    std::cout << static_cast<int>(buses) << '\n';
    return 0;
}
