#include <cstdio>
#include <cctype>

#define MAX_N 100000
#define MAX_H 1000000000
#define MAX_W 1000000000

int h, w, n;
long long ans[11];
int X[MAX_H + 1][MAX_W + 1];

int read() {
    int f, c, x;
    while (!isdigit(c = getchar()) && c != '-'); 
    c == '-' ? (f = 1, x = 0) : (f = 0, x = c - '0');
    while (isdigit(c = getchar())) 
        x = (x << 3) + (x << 1) + c - '0';
    return f ? -x : x;
}

int main() {
    h = read(); w = read(); n = read();
    long long total_subrectangles = (long long)(h - 2) * (w - 2);
    ans[0] = total_subrectangles;

    for (int i = 1; i <= n; ++i) {
        int x = read(), y = read();
        for (int j = x - 1; j < x + 2; ++j) {
            for (int k = y - 1; k < y + 2; ++k) {
                if (j >= 1 && j <= h && k >= 1 && k <= w) {
                    --ans[X[j][k]];
                    ++ans[++X[j][k]];
                }
            }
        }
    }

    for (int i = 0; i <= 9; ++i) 
        printf("%lld\n", ans[i]);

    return 0;
}
