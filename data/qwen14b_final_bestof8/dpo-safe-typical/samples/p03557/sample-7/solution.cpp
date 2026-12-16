#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> A(n), B(n), C(n);

    // Read all inputs in one loop
    for (int i = 0; i < n; ++i) {
        std::cin >> A[i] >> B[i] >> C[i];
    }

    // Sort the arrays
    std::sort(A.begin(), A.end());
    std::sort(C.begin(), C.end());

    long long ret = 0;
    for (int i = 0; i < n; ++i) {
        // Count how many elements in A are less than B[i]
        int a_cnt = std::upper_bound(A.begin(), A.end(), B[i] - 1) - A.begin();
        
        // Count how many elements in C are greater than B[i]
        int b_cnt = C.end() - std::lower_bound(C.begin(), C.end(), B[i] + 1);
        
        ret += static_cast<long long>(a_cnt) * b_cnt;
    }
    
    std::cout << ret << '\n';
    return 0;
}
