#include <cstdio>
#include <cctype>

constexpr int MAX_H = 1000000000;
constexpr int MAX_W = 1000000000;
constexpr int MAX_N = 100000;
constexpr int MAX_J = 10;

int h, w, n;
long long ans[MAX_J + 1];

int main() {
    // Inline function for reading integers
    auto read_int = []() -> int {
        int f = 0, x = 0;
        char c;
        while (!isdigit(c = getchar()) && c != '-');
        if (c == '-') f = 1;
        else x = c - '0';
        while (isdigit(c = getchar())) {
            x = (x << 3) + (x << 1) + c - '0';
        }
        return f ? -x : x;
    };

    h = read_int();
    w = read_int();
    n = read_int();

    ans[0] = static_cast<long long>(h - 2) * (w - 2);
    int ma[MAX_H + 1][MAX_W + 1] = {0};

    for (int i = 0; i < n; ++i) {
        int x = read_int(), y = read_int();
        for (int j = 0; j < 3; ++j) {
            int X = x + j;
            for (int k = 0; k < 3; ++k) {
                int Y = y + k;
                if (X >= 3 && X <= h && Y >= 3 && Y <= w) {
                    ans[ma[X][Y]]--;
                    ans[++ma[X][Y]]++;
                }
            }
        }
    }

    for (int i = 0; i <= 9; ++i) {
        printf("%lld\n", ans[i]);
    }

    return 0;
}
