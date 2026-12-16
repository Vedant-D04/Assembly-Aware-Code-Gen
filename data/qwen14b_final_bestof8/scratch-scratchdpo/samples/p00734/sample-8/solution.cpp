#include <cstdio>
#define N (100+1)

int t[N], h[N], i, j, n, m, ts, hs, a, b, d, x, y;

int main() {
    for(;;) {
        scanf("%d%d", &n, &m);
        if(n==0 && m==0) break;
        ts = hs = 0;
        for(i=1; i<=n; ++i) {
            scanf("%d", &t[i]);
            ts += t[i];
        }
        for(i=1; i<=m; ++i) {
            scanf("%d", &h[i]);
            hs += h[i];
        }
        d = 1000000;
        for(i=1; i<=n; ++i) {
            for(j=1; j<=m; ++j) {
                x = abs((ts-t[i]+h[j])-(hs-h[j]+t[i]));
                if(x<d) {
                    d = x;
                    a = t[i];
                    b = h[j];
                }
            }
        }
        if(d==(ts-hs)) printf("-1\n");
        else printf("%d %d\n", a, b);
    }
    return 0;
}
