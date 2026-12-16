#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, E, T;
    std::cin >> N >> E >> T;
    
    std::vector<int> x(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> x[i];
    }
    
    long long total_time = 0;
    for (int i = 0; i < N; ++i) {
        total_time += std::max(0, T - (total_time - x[i]));
        total_time += x[i + 1] - x[i] + (i == N - 1 ? E - x[N - 1] : 0);
    }
    
    std::cout << total_time << std::endl;
    return 0;
}
