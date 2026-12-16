#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, X;
    std::cin >> N >> X;
    
    std::vector<int> m(N);
    int total_base = 0;
    for (int i = 0; i < N; ++i) {
        std::cin >> m[i];
        total_base += m[i];
    }
    
    if (X == total_base) {
        std::cout << N;
        return 0;
    }
    
    int remaining = X - total_base;
    int max_doughnuts = N;
    
    std::sort(m.begin(), m.end());
    
    for (int i = 0; i < N; ++i) {
        int additional = remaining / m[i];
        max_doughnuts += additional;
        remaining -= additional * m[i];
        if (remaining == 0) break;
    }
    
    std::cout << max_doughnuts;
    return 0;
}
