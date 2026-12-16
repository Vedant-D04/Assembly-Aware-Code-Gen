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
    int buses = 0;
    for (int i = 0; i < N;) {
        int start = T[i];
        int end = start + K;
        int count = 0;
        while (i < N && T[i] <= end) {
            ++count;
            if (count == C) {
                ++buses;
                count = 0;
                end = T[i] + K;
            }
            ++i;
        }
        if (count > 0) {
            ++buses;
        }
    }
    std::cout << buses << std::endl;
    return 0;
}
