#include <cstdio>
#include <map>
using namespace std;

int read() {
    int c, x = 0, sign = 1;
    while (!isdigit(c = getchar()) && c != '-');
    if (c == '-') sign = -1;
    else x = c - '0';
    while (isdigit(c = getchar())) x = x * 10 + c - '0';
    return sign * x;
}

int main() {
    int h = read(), w = read(), n = read();
    long long ans[11] = {0};
    map<pair<int, int>, int> ma;
    ans[0] = 1LL * (h - 2) * (w - 2);

    for (int i = 0; i < n; ++i) {
        int x = read(), y = read();
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                int nx = x + dx, ny = y + dy;
                if (nx >= 3 && nx <= h && ny >= 3 && ny <= w) {
                    auto it = ma.find({nx, ny});
                    if (it != ma.end()) {
                        ans[it->second]--;
                        ans[++it->second]++;
                    } else {
                        ma[{nx, ny}] = 1;
                        ans[1]++;
                    }
                }
            }
        }
    }

    for (int i = 0; i <= 9; ++i) printf("%lld\n", ans[i]);
    return 0;
}
