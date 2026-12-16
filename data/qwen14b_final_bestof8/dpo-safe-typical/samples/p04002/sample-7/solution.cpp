#include <cstdio>
#include <unordered_map>
using namespace std;

inline int read() {
    int f = 1, c, x = 0;
    while (!isdigit(c = getchar()) && c != '-');
    if (c == '-') f = -1;
    else x = c - '0';
    while (isdigit(c = getchar())) x = (x << 3) + (x << 1) + c - '0';
    return f * x;
}

int main() {
    long long h = read(), w = read(), n = read();
    long long ans[10] = {0};
    unordered_map<int, unordered_map<int, int>> ma;
    
    ans[0] = (h - 2) * (w - 2);
    
    for (int i = 0; i < n; ++i) {
        int x = read(), y = read();
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                int nx = x + dx, ny = y + dy;
                if (nx >= 1 && nx <= h - 2 && ny >= 1 && ny <= w - 2) {
                    int& count = ma[nx][ny];
                    --ans[count];
                    ++count;
                    ++ans[count];
                }
            }
        }
    }
    
    for (int i = 0; i < 10; ++i) printf("%lld\n", ans[i]);
    return 0;
}
