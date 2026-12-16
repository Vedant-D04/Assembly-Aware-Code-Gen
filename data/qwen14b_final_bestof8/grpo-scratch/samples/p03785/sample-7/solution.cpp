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
        int start = i;
        int end = std::lower_bound(T.begin() + i, T.end(), T[start] + K) - T.begin();
        while (end - start > C) {
            --end;
        }
        buses++;
        i = end;
    }

    std::cout << buses << std::endl;
    return 0;
}
