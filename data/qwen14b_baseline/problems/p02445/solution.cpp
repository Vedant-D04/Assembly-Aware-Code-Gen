#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> A(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> A[i];
    }

    int q;
    std::cin >> q;
    for (int i = 0; i < q; ++i) {
        int b, e, t;
        std::cin >> b >> e >> t;
        int length = e - b;
        for (int k = 0; k < length; ++k) {
            std::swap(A[b + k], A[t + k]);
        }
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            std::cout << " ";
        }
        std::cout << A[i];
    }
    std::cout << "\n";

    return 0;
}
