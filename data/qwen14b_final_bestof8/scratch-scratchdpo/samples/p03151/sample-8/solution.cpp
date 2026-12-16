#include <cstdio>
int n, a[100005], b[100005];
long long sum_a = 0, sum_b = 0, ans = 0;
int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) {
        scanf("%d%d", &a[i], &b[i]);
        sum_a += a[i];
        sum_b += b[i];
    }
    if (sum_a < sum_b) {
        printf("-1\n");
        return 0;
    }
    for (int i = 1; i <= n; ++i) {
        if (a[i] < b[i]) {
            ans += b[i] - a[i];
            a[i] = b[i];
        }
    }
    if (ans > sum_a - sum_b) {
        printf("-1\n");
    } else {
        printf("%lld\n", ans);
    }
    return 0;
}
