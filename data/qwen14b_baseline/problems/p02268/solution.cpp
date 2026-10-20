#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> S(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> S[i];
    }

    int q;
    std::cin >> q;
    std::vector<int> T(q);
    for (int i = 0; i < q; ++i) {
        std::cin >> T[i];
    }

    int C = 0;
    for (int t : T) {
        if (std::binary_search(S.begin(), S.end(), t)) {
            ++C;
        }
    }

    std::cout << C << std::endl;

    return 0;
}
