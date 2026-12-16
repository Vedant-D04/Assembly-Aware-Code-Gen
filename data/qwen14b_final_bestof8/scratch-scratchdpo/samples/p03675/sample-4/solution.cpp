#include <cstdio>

int n, a;

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) {
        scanf("%d", &a);
        if (i & 1) printf("%d ", a);
    }
    for (int i = n - 1; i >= 0; --i) {
        scanf("%d", &a);
        if (!(i & 1)) printf("%d ", a);
    }
}
