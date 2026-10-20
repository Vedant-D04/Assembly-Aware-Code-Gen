#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    
    std::vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }
    
    std::sort(A.begin(), A.end());
    
    long long max_sum = 0;
    for (int i = 0; i < N - 1; ++i) {
        max_sum += A[N - 1 - i] - A[i];
    }
    
    std::cout << max_sum << std::endl;
    
    return 0;
}
