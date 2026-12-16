#include <cstdio>
int n, a, b, t;
int main() {
    scanf("%d", &n);
    while (--n) {
        scanf("%d%d", &a, &b);
        if (a == 1 || b == 1) ++t;
    }
    puts(t & 1 ? "Alice" : "Bob");
    return 0;
}
