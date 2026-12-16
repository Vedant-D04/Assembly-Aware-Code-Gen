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

    double last_departure = T[0] + K;
    int bus_count = 1;
    int current_capacity = C;

    for(int i = 1; i < N; ++i) {
        if(T[i] > last_departure || current_capacity == 0) {
            ++bus_count;
            last_departure = T[i] + K;
            current_capacity = C - 1;
        } else {
            --current_capacity;
        }
    }

    std::cout << bus_count << std::endl;
    return 0;
}
