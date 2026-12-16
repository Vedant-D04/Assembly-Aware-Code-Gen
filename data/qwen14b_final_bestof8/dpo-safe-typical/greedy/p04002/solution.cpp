#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 100005;
const int MAXH = 1000000000;
const int MAXW = 1000000000;

int h, w, n;
int a[MAXN], b[MAXN];
long long ans[11];

int main() {
    scanf("%d%d%d", &h, &w, &n);
    ans[0] = 1LL * (h - 2) * (w - 2);

    for (int i = 0; i < n; ++i) {
        scanf("%d%d", &a[i], &b[i]);
    }

    sort(a, a + n);
    sort(b, b + n);

    for (int i = 0; i < n; ++i) {
        int x = a[i];
        int y = b[i];
        for (int j = 0; j < 3; ++j) {
            int X = x + j;
            if (X >= 3 && X <= h) {
                for (int k = 0; k < 3; ++k) {
                    int Y = y + k;
                    if (Y >= 3 && Y <= w) {
                        --ans[0];
                        ++ans[1];
                    }
                }
            }
        }
    }

    for (int i = 0; i <= 9; ++i) {
        printf("%lld\n", ans[i]);
    }

    return 0;
}
