#include <cstdio>

const int MAXN = 100005;
const int MAXH = 1000000000;
const int MAXW = 1000000000;

long long ans[11];
bool painted[MAXH + 1][MAXW + 1];
int X[MAXN], Y[MAXN];

inline int read() {
    int f = 0, x = 0;
    char c;
    do {
        c = getchar();
    } while (!isdigit(c) && c != '-');
    if (c == '-') {
        f = 1;
        c = getchar();
    }
    do {
        x = (x << 3) + (x << 1) + c - '0';
        c = getchar();
    } while (isdigit(c));
    return f ? -x : x;
}

int main() {
    int h = read(), w = read(), n = read();

    // Initialize ans array
    for (int i = 0; i <= 9; ++i) {
        ans[i] = 0;
    }
    ans[0] = 1LL * (h - 2) * (w - 2);

    // Read all inputs at once
    for (int i = 1; i <= n; ++i) {
        X[i] = read();
        Y[i] = read();
    }

    // Process each painted cell
    for (int i = 1; i <= n; ++i) {
        int x = X[i], y = Y[i];
        for (int j = 0; j < 3; ++j) {
            int nx = x + j;
            if (nx >= 3 && nx <= h) {
                for (int k = 0; k < 3; ++k) {
                    int ny = y + k;
                    if (ny >= 3 && ny <= w) {
                        painted[nx][ny] = true;
                    }
                }
            }
        }
    }

    // Count the number of 3x3 subrectangles with exactly j black cells
    for (int i = 3; i <= h; ++i) {
        for (int j = 3; j <= w; ++j) {
            int cnt = painted[i-2][j-2] + painted[i-2][j-1] + painted[i-2][j]
                     + painted[i-1][j-2] + painted[i-1][j-1] + painted[i-1][j]
                     + painted[i][j-2] + painted[i][j-1] + painted[i][j];
            ans[cnt]++;
        }
    }

    // Print the results
    for (int i = 0; i <= 9; ++i) {
        printf("%lld\n", ans[i]);
    }

    return 0;
}
