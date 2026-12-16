#include <cstdio>
#include <vector>

using namespace std;

int main() {
    long long h, w, n;
    scanf("%lld %lld %lld", &h, &w, &n);
    
    long long ans[10] = {0};
    if (h >= 3 && w >= 3) {
        ans[0] = (h - 2) * (w - 2);
    }
    
    vector<vector<long long>> grid(h + 2, vector<long long>(w + 2, 0));
    
    for (long long i = 0; i < n; ++i) {
        long long x, y;
        scanf("%lld %lld", &x, &y);
        
        for (long long j = -1; j <= 1; ++j) {
            for (long long k = -1; k <= 1; ++k) {
                if (x + j >= 1 && x + j <= h && y + k >= 1 && y + k <= w) {
                    long long prev = grid[x + j][y + k];
                    grid[x + j][y + k]++;
                    ans[prev]--;
                    ans[grid[x + j][y + k]]++;
                }
            }
        }
    }
    
    for (long long i = 0; i < 10; ++i) {
        printf("%lld\n", ans[i]);
    }
    
    return 0;
}
