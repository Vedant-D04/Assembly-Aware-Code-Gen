#include <cstdio>
#include <cctype>
#include <map>
using namespace std;

inline int read() {
    int f = 0, c, x = 0;
    while (!isdigit(c = getchar()) && c != '-');
    if (c == '-') f = 1;
    else x = c - '0';
    while (isdigit(c = getchar())) x = (x << 3) + (x << 1) + c - '0';
    return f ? -x : x;
}

const int MAX_N = 100000;
int h, w, n, X, Y;
long long ans[10] = {0};
map<pair<int, int>, int> ma;

int main() {
    h = read(); w = read(); n = read();
    ans[0] = 1LL * (h - 2) * (w - 2);
    
    for (int x, y, i = 1; i <= n; ++i) {
        x = read(); y = read();
        for (int j = 0; j < 3; ++j) {
            X = x + j;
            for (int k = 0; k < 3; ++k) {
                Y = y + k;
                if (X >= 3 && X <= h && Y >= 3 && Y <= w) {
                    auto it = ma.find({X, Y});
                    if (it != ma.end()) {
                        --ans[it->second];
                        ++it->second;
                        ++ans[it->second];
                    } else {
                        ma[{X, Y}] = 1;
                        --ans[0];
                        ++ans[1];
                    }
                }
            }
        }
    }
    
    for (int i = 0; i <= 9; ++i) printf("%lld\n", ans[i]);
    return 0;
}
