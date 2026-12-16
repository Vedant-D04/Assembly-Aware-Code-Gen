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
    for (int i = 0; i < n; ++i) {
        b.push_back(a[i]);
        std::reverse(b.begin(), b.end());
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            std::cout << " ";
        }
        std::cout << b[i];
    }
    std::cout << "\n";

    return 0;
}
