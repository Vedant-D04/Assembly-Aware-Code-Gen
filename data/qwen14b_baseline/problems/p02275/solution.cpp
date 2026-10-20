#include <iostream>
#include <vector>

void countingSort(std::vector<int>& A, std::vector<int>& B, int k) {
    std::vector<int> C(k + 1, 0);

    // Count the occurrences of each element
    for (int j = 0; j < A.size(); ++j) {
        C[A[j]]++;
    }

    // Modify C such that C[i] contains the number of elements less than or equal to i
    for (int i = 1; i <= k; ++i) {
        C[i] += C[i - 1];
    }

    // Build the output array B
    for (int j = A.size() - 1; j >= 0; --j) {
        B[C[A[j]] - 1] = A[j];
        C[A[j]]--;
    }
}

int main() {
    int n;
    std::cin >> n;
    std::vector<int> A(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> A[i];
    }

    const int k = 10000; // Maximum possible value in A
    std::vector<int> B(n);

    countingSort(A, B, k);

    for (int i = 0; i < n; ++i) {
        std::cout << B[i];
        if (i < n - 1) {
            std::cout << " ";
        }
    }
    std::cout << std::endl;

    return 0;
}
