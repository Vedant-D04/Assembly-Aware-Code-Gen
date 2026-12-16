#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<int> A(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> A[i];
    }

    std::vector<int> B(m);
    for (int i = 0; i < m; ++i) {
        std::cin >> B[i];
    }

    // Sort both vectors
    std::sort(A.begin(), A.end());
    std::sort(B.begin(), B.end());

    // Use two pointers to find the difference
    int i = 0, j = 0;
    while (i < n && j < m) {
        if (A[i] < B[j]) {
            std::cout << A[i++] << "\n";
        } else if (A[i] > B[j]) {
            ++j;
        } else {
            ++i;
            ++j;
        }
    }

    // Print remaining elements from A
    while (i < n) {
        std::cout << A[i++] << "\n";
    }

    // Print remaining elements from B
    while (j < m) {
        std::cout << B[j++] << "\n";
    }

    return 0;
}
