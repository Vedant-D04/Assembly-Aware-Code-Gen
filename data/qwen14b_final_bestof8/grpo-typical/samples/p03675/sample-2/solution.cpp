#include <cstdio>
#include <vector>

int main() {
    int n;
    scanf("%d", &n);

    std::vector<int> a(n / 2 + n % 2);
    std::vector<int> b(n / 2);

    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        if (i % 2 == 0) {
            a[i / 2] = x;
        } else {
            b[i / 2] = x;
        }
    }

    if (n % 2 == 0) {
        for (int i = b.size() - 1; i >= 0; --i) {
            printf("%d ", b[i]);
        }
        for (int i = a.size() - 1; i >= 0; --i) {
            printf("%d ", a[i]);
        }
    } else {
        for (int i = a.size() - 1; i >= 0; --i) {
            printf("%d ", a[i]);
        }
        for (int i = b.size() - 1; i >= 0; --i) {
            printf("%d ", b[i]);
        }
    }

    printf("\n");
    return 0;
}
