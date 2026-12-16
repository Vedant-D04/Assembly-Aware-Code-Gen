#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> A(N), B(N), C(N);
    for (int i = 0; i < N; ++i) std::cin >> A[i];
    for (int i = 0; i < N; ++i) std::cin >> B[i];
    for (int i = 0; i < N; ++i) std::cin >> C[i];
    
    std::sort(A.begin(), A.end());
    std::sort(B.begin(), B.end());
    std::sort(C.begin(), C.end());
    
    long long count = 0;
    for (int i = 0, j = 0, k = 0; i < N; ++i) {
        while (j < N && B[j] <= A[i]) ++j;
        while (k < N && C[k] <= B[j]) ++k;
        if (j < N && k < N) count += N - k;
    }
    
    std::cout << count << std::endl;
    return 0;
}
