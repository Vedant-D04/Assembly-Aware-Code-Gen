#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, X;
    std::cin >> N >> X;
    
    std::vector<int> mi(N);
    int sum_mi = 0;
    for (int i = 0; i < N; ++i) {
        std::cin >> mi[i];
        sum_mi += mi[i];
    }
    
    int remaining = X - sum_mi;
    int max_doughnuts = N;
    
    std::sort(mi.begin(), mi.end());
    
    for (int i = 0; i < N; ++i) {
        int additional = remaining / mi[i];
        max_doughnuts += additional;
        remaining %= mi[i];
    }
    
    std::cout << max_doughnuts << std::endl;
    return 0;
}
