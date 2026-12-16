#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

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

    long long result = 0;
    for (int i = 0; i < N; ++i) {
        int b = std::upper_bound(B.begin(), B.end(), A[i]) - B.begin();
        int c = std::upper_bound(C.begin(), C.end(), B[i]) - C.begin();
        if (b < N && c < N && B[b] > A[i] && C[c] > B[i]) {
            result += (N - b) * (N - c);
        }
    }

    std::cout << result << '\n';

    return 0;
}
