#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, C, K;
    std::cin >> N >> C >> K;

    std::vector<int> T(N);
    for(int i = 0; i < N; ++i) {
        std::cin >> T[i];
    }

    std::sort(T.begin(), T.end());

    int bus_count = 0;
    for(int i = 0; i < N; ) {
        int start_time = T[i];
        int end_time = start_time + K;
        int count = 0;

        while(i < N && T[i] <= end_time && count < C) {
            ++i;
            ++count;
        }

        ++bus_count;
    }

    std::cout << bus_count << std::endl;

    return 0;
}
