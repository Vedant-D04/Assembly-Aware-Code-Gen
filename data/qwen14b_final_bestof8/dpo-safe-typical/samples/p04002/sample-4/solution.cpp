#include <cstdio>

using namespace std;

const int MAX_H = 1000000000;
const int MAX_W = 1000000000;
const int MAX_N = 100000;

int h, w, n;
int painted[MAX_H + 5][MAX_W + 5];
long long ans[11];

void read_int(int &x) {
    int f = 0, c;
    while ((c = getchar()) != '-' && !isdigit(c));
    if (c == '-') f = 1, x = 0;
    else x = c - '0';
    while (isdigit((c = getchar()))) x = (x << 3) + (x << 1) + c - '0';
    if (f) x = -x;
}

int main() {
    read_int(h); read_int(w); read_int(n);

    // Initialize the answer array
    ans[0] = 1LL * (h - 2) * (w - 2);
    
    // Mark the painted cells
    for (int i = 0; i < n; ++i) {
        int x, y;
        read_int(x); read_int(y);
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                int nx = x + dx;
                int ny = y + dy;
                if (nx >= 3 && nx <= h && ny >= 3 && ny <= w) {
                    --ans[painted[nx][ny]];
                    ++painted[nx][ny];
                }
            }
        }
    }

    // Output the results
    for (int i = 0; i <= 9; ++i) {
        printf("%lld\n", ans[i]);
    }

    return 0;
}
