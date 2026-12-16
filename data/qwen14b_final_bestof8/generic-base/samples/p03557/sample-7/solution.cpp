#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> A(N), B(N), C(N);
    
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }
    for (int i = 0; i < N; ++i) {
        std::cin >> B[i];
    }
    for (int i = 0; i < N; ++i) {
        std::cin >> C[i];
    }
    
    std::sort(A.begin(), A.end());
    std::sort(B.begin(), B.end());
    std::sort(C.begin(), C.end());
    
    long long count = 0;
    
    for (int i = 0; i < N; ++i) {
        int j = std::upper_bound(B.begin(), B.end(), A[i]) - B.begin();
        int k = std::upper_bound(C.begin(), C.end(), B[i]) - C.begin();
        
        count += 1LL * (N - j) * (N - k);
    }
    
    std::cout << count << std::endl;
    
    return 0;
}
