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

    int result = 0;
    for (int i = 0; i < std::min(n, m); ++i) {
        if (A[i] < B[i]) {
            result = 1;
            break;
        } else if (A[i] > B[i]) {
            result = 0;
            break;
        }
    }

    if (result == 0 && n < m) {
        result = 1;
    }

    std::cout << result << std::endl;

    return 0;
}
