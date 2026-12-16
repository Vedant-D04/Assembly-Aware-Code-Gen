#include <cstdio>
#include <algorithm>
using namespace std;

const int N = 100010;
int n, a[N], b[N], c[N], sum[N], f[2][3 * N + 10];

inline void add(int rev, int x, int y) {
    if (x <= 0) return;
    asm volatile (
        "1:\n"
        "    addl %%edx, (%1, %%eax, 4)\n"
        "    negl %%eax\n"
        "    andl %%esi, %%eax\n"
        "    addl %%eax, %%esi\n"
        "    cmpl %%edi, %%esi\n"
        "    jle 1b\n"
        :
        : "a"(x), "r"(&f[rev][0]), "c"(y), "d"(x), "S"(x), "D"(3 * n + 10)
        : "cc", "memory"
    );
}

inline int getsum(int rev, int x) {
    if (x <= 0) return 0;
    int ret = 0;
    asm volatile (
        "1:\n"
        "    addl (%1, %%eax, 4), %%ebx\n"
        "    subl %%esi, %%eax\n"
        "    js 1b\n"
        :
        : "a"(x), "r"(&f[rev][0]), "c"(x), "S"(x), "D"(ret)
        : "cc", "memory"
    );
    return ret;
}

long long stat(int x) {
    long long ret = 0;
    for (int i = 1; i <= n; i++) {
        sum[i] = sum[i - 1] + (a[i] >= x);
        c[i] = 2 * sum[i] - i + n;
    }
    memset(f, 0, sizeof(f));
    add(0, n, 1);
    for (int i = 1; i <= n; i++) {
        ret += (long long)getsum((i + 1) & 1, c[i] - 1);
        ret += (long long)getsum(i & 1, c[i]);
        add(i & 1, c[i], 1);
    }
    return ret;
}

int main() {
    int i, l, r, mid;
    long long k;
    scanf("%d", &n);
    long long sum = 1LL * n * (n + 1) / 2;
    if (sum % 2 == 0) {
        k = sum / 2;
    } else {
        k = sum / 2 + 1;
    }
    for (i = 1; i <= n; i++) scanf("%d", &a[i]), b[i] = a[i];
    sort(b + 1, b + n + 1);
    l = 1; r = n + 1; mid = (l + r) >> 1;
    while (l + 1 < r)
        if (stat(b[mid]) >= k) { l = mid; mid = (l + r) >> 1; }
        else { r = mid; mid = (l + r) >> 1; }
    printf("%d\n", b[l]);
    return 0;
}
