#include <cstdio>
#include <cctype>
using namespace std;

int read() {
    int f, c, x;
    while (!isdigit(c = getchar()) && c != '-') c = getchar();
    if (c == '-') f = 1, c = getchar(), x = 0;
    else f = 0, x = c - '0';
    while (isdigit(c = getchar())) x = (x << 3) + (x << 1) + c - '0';
    return f ? -x : x;
}

int h, w, n, X, Y;
long long ans[10];

int main() {
    h = read(); w = read(); n = read();
    ans[0] = 1LL * (h - 2) * (w - 2);

    for (int x, y, i = 1; i <= n; ++i) {
        x = read(); y = read();
        for (int j = -1; j < 2; ++j) {
            X = x + j;
            if (X < 3 || X > h - 2) continue;
            for (int k = -1; k < 2; ++k) {
                Y = y + k;
                if (Y < 3 || Y > w - 2) continue;
                ans[--ans[(X - 2) * (w - 2) + (Y - 2)]]]++;
            }
        }
    }

    for (int i = 0; i < 10; ++i) printf("%lld\n", ans[i]);
    return 0;
}
