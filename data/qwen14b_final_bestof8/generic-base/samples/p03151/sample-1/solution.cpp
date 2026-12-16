#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;

    std::vector<long long> A(N), B(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }
    for (int i = 0; i < N; ++i) {
        std::cin >> B[i];
    }

    long long total_A = 0, total_B = 0;
    int changes = 0;

    for (int i = 0; i < N; ++i) {
        total_A += A[i];
        total_B += B[i];
        if (A[i] < B[i]) {
            changes += B[i] - A[i];
        }
    }

    if (total_A < total_B) {
        std::cout << -1 << std::endl;
    } else {
        std::cout << changes << std::endl;
    }

    return 0;
}
