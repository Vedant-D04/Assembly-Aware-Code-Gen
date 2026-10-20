#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> A(N);
    
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }
    
    int swap_count = 0;
    for (int i = 0; i < N - 1; ++i) {
        for (int j = N - 1; j > i; --j) {
            if (A[j] < A[j - 1]) {
                std::swap(A[j], A[j - 1]);
                ++swap_count;
            }
        }
    }
    
    for (int i = 0; i < N; ++i) {
        std::cout << A[i];
        if (i < N - 1) {
            std::cout << " ";
        }
    }
    std::cout << std::endl;
    
    std::cout << swap_count << std::endl;
    
    return 0;
}
