#include <cstdio>
#include <vector>

const int MAXN = 100005;
const int MAXH = 1000000005;
const int MAXW = 1000000005;

long long ans[11];
int h, w, n;
int X, Y;
int ma[MAXH][MAXW];

int main() {
    scanf("%d%d%d", &h, &w, &n);
    ans[0] = 1LL * (h - 2) * (w - 2);

    for (int i = 1; i <= n; ++i) {
        scanf("%d%d", &X, &Y);
        for (int j = 0; j < 3; ++j) {
            if (X + j >= 3 && X + j <= h) {
                for (int k = 0; k < 3; ++k) {
                    if (Y + k >= 3 && Y + k <= w) {
                        int& val = ma[X + j][Y + k];
                        ans[val]--;
                        ans[++val]++;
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
