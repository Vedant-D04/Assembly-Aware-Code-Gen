#include <iostream>
#include <vector>

int main() {
    long long N, K;
    std::cin >> N >> K;
    
    std::vector<long long> A(N);
    for(long long i = 0; i < N; ++i) {
        std::cin >> A[i];
    }
    
    long long current_town = 0;
    for(long long i = 0; i < K; ++i) {
        current_town = A[current_town] - 1;
    }
    
    std::cout << current_town + 1 << std::endl;
    
    return 0;
}
