#include <iostream>
#include <vector>
#include <algorithm>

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

    std::vector<int> result;
    int i = 0, j = 0;
    while (i < n && j < m) {
        if (A[i] < B[j]) {
            result.push_back(A[i]);
            ++i;
        } else if (A[i] > B[j]) {
            ++j;
        } else {
            ++i;
            ++j;
        }
    }
    while (i < n) {
        result.push_back(A[i]);
        ++i;
    }

    for (int num : result) {
        std::cout << num << "\n";
    }

    return 0;
}
