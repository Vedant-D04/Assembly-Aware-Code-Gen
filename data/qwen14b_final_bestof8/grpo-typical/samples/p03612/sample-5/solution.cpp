#include <iostream>
#include <vector>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    int ans = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] == i + 1) {
            if (i == n - 1) {
                std::swap(a[i], a[i - 1]);
            } else {
                std::swap(a[i], a[i + 1]);
            }
            ++ans;
        }
    }

    std::cout << ans << '\n';
    return 0;
}
