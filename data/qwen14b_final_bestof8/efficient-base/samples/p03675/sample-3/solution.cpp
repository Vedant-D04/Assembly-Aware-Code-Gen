#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::scanf("%d", &n);
    std::vector<int> a(n);
    for(int i = 0; i < n; ++i) {
        std::scanf("%d", &a[i]);
    }
    for(int i = 0; i < n; ++i) {
        std::printf("%d ", a[(n - 1 - i) / 2]);
        if((n - 1 - i) % 2 == 0 && (n - 1 - i) != 0) {
            std::printf("%d ", a[(n - 2 - i) / 2]);
        }
    }
    std::printf("\n");
    return 0;
}
