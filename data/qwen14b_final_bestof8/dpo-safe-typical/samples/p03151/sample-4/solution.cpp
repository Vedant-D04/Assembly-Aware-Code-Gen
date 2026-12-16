#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n), b(n);
    long long asum = 0, bsum = 0, needsum = 0, excess = 0;

    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
        asum += a[i];
    }

    for (int i = 0; i < n; ++i) {
        std::cin >> b[i];
        bsum += b[i];
        if (a[i] > b[i]) {
            excess += a[i] - b[i];
        } else {
            needsum += b[i] - a[i];
        }
    }

    if (asum != bsum || needsum > excess) {
        std::cout << -1 << '\n';
        return 0;
    }

    std::cout << needsum << '\n';
    return 0;
}
