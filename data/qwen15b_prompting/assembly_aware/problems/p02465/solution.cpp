#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<int> A(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> A[i];
    }

    std::vector<int> B(m);
    for (int i = 0; i < m; ++i) {
        std::cin >> B[i];
    }

    std::sort(A.begin(), A.end());
    std::sort(B.begin(), B.end());

    auto itA = A.begin();
    auto itB = B.begin();

    while (itA != A.end() && itB != B.end()) {
        if (*itA < *itB) {
            std::cout << *itA << '\n';
            ++itA;
        } else if (*itA > *itB) {
            ++itB;
        } else {
            ++itA;
            ++itB;
        }
    }

    while (itA != A.end()) {
        std::cout << *itA << '\n';
        ++itA;
    }

    while (itB != B.end()) {
        std::cout << *itB << '\n';
        ++itB;
    }

    return 0;
}
