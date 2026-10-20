#include <iostream>
#include <vector>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    long long operations = 0;
    for (int i = 1; i < N; ++i) {
        if (A[i] < A[i - 1]) {
            std::cout << -1 << std::endl;
            return 0;
        }
        operations += A[i] - A[i - 1];
    }

    std::cout << operations << std::endl;
    return 0;
}
