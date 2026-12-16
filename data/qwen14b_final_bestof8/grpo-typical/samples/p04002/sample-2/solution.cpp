#include <cstdio>
#include <vector>

const int MAXN = 100000;
const int MAXH = 1000000000;
const int MAXW = 1000000000;

int h, w, n;
long long ans[11];
bool grid[MAXH + 2][MAXW + 2];

inline int read() {
    int f = 0, x = 0;
    char c = getchar();
    while (!isdigit(c) && c != '-') c = getchar();
    if (c == '-') f = 1, c = getchar();
    while (isdigit(c)) x = x * 10 + c - '0', c = getchar();
    return f ? -x : x;
}

int main() {
    h = read(); w = read(); n = read();
    ans[0] = 1LL * (h - 2) * (w - 2);

    for (int i = 1; i <= n; ++i) {
        int x = read(), y = read();
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                int nx = x + dx, ny = y + dy;
                if (nx >= 1 && nx <= h && ny >= 1 && ny <= w) {
                    ans[grid[nx][ny] ? 0 : 1]++;
                    grid[nx][ny] ^= true;
                }
            }
        }
    }

    for (int i = 0; i <= 9; ++i) printf("%lld\n", ans[i]);
    return 0;
}
