#include <cstdio>
#include <algorithm>

const int MAXN = 20;

int main() {
    int n;
    int v[MAXN], c[MAXN];

    scanf("%d", &n);
    for (int i = 0; i < n; ++i) {
        scanf("%d", &v[i]);
    }
    for (int i = 0; i < n; ++i) {
        scanf("%d", &c[i]);
    }

    int ans = 0;
    for (int i = 0; i < n; ++i) {
        ans += std::max(0, v[i] - c[i]);
    }

    printf("%d\n", ans);
    
    return 0;
}
