#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::scanf("%d", &n);
    std::vector<int> a(n);

    for (int i = 0; i < n; ++i) {
        std::scanf("%d", &a[i]);
    }

    if (n > 1) {
        std::reverse(a.begin() + 1, a.end());
    }

    for (int i = 0; i < n; ++i) {
        if (i % 2 == 0) {
            std::printf("%d ", a[i]);
        }
    }

    for (int i = n - 1; i >= 0; --i) {
        if (i % 2 != 0) {
            std::printf("%d ", a[i]);
        }
    }

    return 0;
}
