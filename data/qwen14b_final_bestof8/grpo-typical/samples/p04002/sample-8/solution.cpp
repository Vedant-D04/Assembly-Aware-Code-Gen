#include <cstdio>
#include <array>

using namespace std;

int read() {
    int f, c, x;
    while (!isdigit(c = getchar()) && c != '-');
    c == '-' ? (f = 1, x = 0) : (f = 0, x = c - '0');
    while (isdigit(c = getchar())) x = (x << 3) + (x << 1) + c - '0';
    return f ? -x : x;
}

int main() {
    int h = read(), w = read(), n = read();
    array<long long, 11> ans = {0};
    const int maxH = 1000000, maxW = 1000000;
    array<array<int, maxW>, maxH> grid = {};

    ans[0] = 1LL * (h - 2) * (w - 2);

    for (int i = 0; i < n; ++i) {
        int x = read(), y = read();
        for (int j = 0; j < 3; ++j) {
            int X = x + j;
            if (X >= 3 && X <= h) {
                for (int k = 0; k < 3; ++k) {
                    int Y = y + k;
                    if (Y >= 3 && Y <= w) {
                        --ans[grid[X - 1][Y - 1]];
                        ++ans[++grid[X - 1][Y - 1]];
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
