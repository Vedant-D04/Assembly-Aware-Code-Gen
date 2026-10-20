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
    
    int min_val = *std::min_element(A.begin(), A.end());
    int max_val = *std::max_element(A.begin(), A.end());
    
    std::cout << max_val - min_val << std::endl;
    
    return 0;
}
