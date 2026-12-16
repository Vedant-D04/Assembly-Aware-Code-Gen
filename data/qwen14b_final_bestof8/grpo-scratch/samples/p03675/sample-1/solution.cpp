#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    std::vector<int> b;
    b.reserve(n);

    for (int i = n - 1; i >= 0; --i) {
        b.push_back(a[i]);
        std::reverse(b.begin(), b.end());
    }

    for (size_t i = 0; i < b.size(); ++i) {
        if (i > 0) {
            std::cout << " ";
        }
        std::cout << b[i];
    }
    std::cout << "\n";

    return 0;
}
