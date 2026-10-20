#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> A(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> A[i];
    }

    int m;
    std::cin >> m;
    std::vector<int> B(m);
    for (int i = 0; i < m; ++i) {
        std::cin >> B[i];
    }

    int j = 0;
    for (int i = 0; i < m && j < n; ++i) {
        while (j < n && A[j] < B[i]) {
            ++j;
        }
        if (j == n || A[j] != B[i]) {
            std::cout << 0;
            return 0;
        }
        ++j;
    }

    std::cout << 1;
    return 0;
}
