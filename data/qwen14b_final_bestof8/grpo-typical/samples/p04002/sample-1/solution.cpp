#include <cstdio>
#include <vector>
#include <utility>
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
    vector<int> ans(10, 0);
    vector<vector<bool>> grid(h, vector<bool>(w, false));
    
    long long total_subrects = 1LL * (h - 2) * (w - 2);
    ans[0] = total_subrects;
    
    for (int i = 0; i < n; ++i) {
        int x = read() - 1, y = read() - 1;
        grid[x][y] = true;
        
        for (int dx = -2; dx <= 0; ++dx) {
            for (int dy = -2; dy <= 0; ++dy) {
                if (x + dx >= 0 && x + dx < h - 2 && y + dy >= 0 && y + dy < w - 2) {
                    int &count = ans[grid[x + dx][y + dy] + grid[x + dx][y + dy + 1] + grid[x + dx][y + dy + 2]
                                      + grid[x + dx + 1][y + dy] + grid[x + dx + 1][y + dy + 1] + grid[x + dx + 1][y + dy + 2]
                                      + grid[x + dx + 2][y + dy] + grid[x + dx + 2][y + dy + 1] + grid[x + dx + 2][y + dy + 2]];
                    --count;
                    ++count;
                }
            }
        }
    }
    
    for (int i = 0; i <= 9; ++i) {
        printf("%lld\n", ans[i]);
    }
    
    return 0;
}
