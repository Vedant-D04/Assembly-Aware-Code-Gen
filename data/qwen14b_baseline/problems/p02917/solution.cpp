#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> B(N - 1);
    for (int i = 0; i < N - 1; ++i) {
        std::cin >> B[i];
    }

    std::vector<int> A(N);
    A[0] = 0; // Start with the smallest possible value for A[0]
    A[N - 1] = 0; // Start with the smallest possible value for A[N-1]

    for (int i = 1; i < N - 1; ++i) {
        A[i] = std::min(B[i], B[i - 1]);
    }

    long long max_sum = 0;
    for (int i = 0; i < N; ++i) {
        max_sum += A[i];
    }

    // Adjust A[0] and A[N-1] to maximize the sum
    if (N > 2) {
        A[0] = std::max(0, B[0] - A[1]);
        A[N - 1] = std::max(0, B[N - 2] - A[N - 2]);
    } else {
        A[0] = B[0] / 2;
        A[N - 1] = B[0] - A[0];
    }

    for (int i = 0; i < N; ++i) {
        max_sum += A[i];
    }

    std::cout << max_sum << std::endl;

    return 0;
}
