#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    long long H;
    int N;
    std::cin >> H >> N;
    
    std::vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }
    
    std::sort(A.begin(), A.end());
    
    long long sum = 0;
    for (int i = 0; i < N; ++i) {
        sum += A[i];
        if (sum >= H) {
            std::cout << "Yes" << std::endl;
            return 0;
        }
    }
    
    std::cout << "No" << std::endl;
    return 0;
}
