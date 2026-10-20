#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    int q;
    std::cin >> q;
    while (q--) {
        int k;
        std::cin >> k;
        auto it = std::lower_bound(a.begin(), a.end(), k);
        std::cout << std::distance(a.begin(), it) << '\n';
    }

    return 0;
}
