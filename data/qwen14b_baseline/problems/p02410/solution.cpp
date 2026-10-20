#include <iostream>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;

    // Read matrix A
    std::vector<std::vector<int>> A(n, std::vector<int>(m));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            std::cin >> A[i][j];
        }
    }

    // Read vector b
    std::vector<int> b(m);
    for (int i = 0; i < m; ++i) {
        std::cin >> b[i];
    }

    // Compute the product Ab
    std::vector<int> c(n, 0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            c[i] += A[i][j] * b[j];
        }
    }

    // Output the result
    for (int i = 0; i < n; ++i) {
        std::cout << c[i] << std::endl;
    }

    return 0;
}
