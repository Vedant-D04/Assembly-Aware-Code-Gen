#include <cstdio>
int n, a[100005], b[100005], c[100005];
long long ans;
int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    for (int i = 1; i <= n; i++) scanf("%d", &b[i]);
    for (int i = 1; i <= n; i++) scanf("%d", &c[i]);
    int pa = 1, pb = 1;
    for (int i = 1; i <= n; i++) {
        while (pa <= n && a[pa] <= b[i]) pa++;
        while (pb <= n && b[pb] <= c[i]) pb++;
        ans += (pa - 1) * (pb - 1);
    }
    printf("%lld\n", ans);
}
