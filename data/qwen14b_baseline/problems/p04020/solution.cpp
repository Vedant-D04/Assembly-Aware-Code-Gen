#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    long long max_pairs = 0;

    // Calculate pairs for each possible difference of 0 or 1
    for (int i = 0; i < N; ++i) {
        if (i == 0) {
            // For the first element, we can only pair it with itself
            max_pairs += A[i] / 2;
        } else if (i == N - 1) {
            // For the last element, we can only pair it with itself
            max_pairs += A[i] / 2;
        } else {
            // For other elements, we can pair them with themselves or with the next element
            max_pairs += std::min(A[i], A[i + 1]);
        }
    }

    std::cout << max_pairs << std::endl;

    return 0;
}
