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

    // Sort the array in non-decreasing order
    std::sort(A.begin(), A.end());

    int max_products = 0;
    for (int i = 0; i < N; ++i) {
        // Set P to be the smallest value that hasn't been used yet
        int P = max_products + 1;
        if (A[i] >= P) {
            ++max_products;
        }
    }

    std::cout << max_products << std::endl;
    return 0;
}
