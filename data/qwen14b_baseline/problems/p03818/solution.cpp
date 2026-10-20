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
    
    std::sort(A.begin(), A.end());
    
    int max_remaining = 1;
    for (int i = 1; i < N; ++i) {
        if (A[i] != A[i - 1]) {
            ++max_remaining;
        }
    }
    
    std::cout << max_remaining << std::endl;
    return 0;
}
