#include <iostream>
#include <vector>

int main() {
    int n, m;
    std::cin >> n;
    std::vector<int> A(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> A[i];
    }
    std::cin >> m;
    std::vector<int> B(m);
    for (int i = 0; i < m; ++i) {
        std::cin >> B[i];
    }

    int i = 0, j = 0;
    while (i < n && j < m) {
        if (A[i] < B[j]) {
            std::cout << A[i] << '\n';
            ++i;
        } else if (A[i] > B[j]) {
            std::cout << B[j] << '\n';
            ++j;
        } else {
            std::cout << A[i] << '\n';
            ++i;
            ++j;
        }
    }

    while (i < n) {
        std::cout << A[i] << '\n';
        ++i;
    }

    while (j < m) {
        std::cout << B[j] << '\n';
        ++j;
    }

    return 0;
}
