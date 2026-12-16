#include <cstdio>
#include <vector>

using namespace std;

int main() {
    int h, w, n;
    scanf("%d%d%d", &h, &w, &n);

    vector<vector<int>> grid(h + 2, vector<int>(w + 2));
    long long ans[10] = {0};

    // Initialize the answer for 0 black cells
    ans[0] = 1LL * (h - 2) * (w - 2);

    for (int i = 0; i < n; ++i) {
        int x, y;
        scanf("%d%d", &x, &y);
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                int nx = x + dx;
                int ny = y + dy;
                if (nx >= 1 && nx <= h && ny >= 1 && ny <= w) {
                    int& count = grid[nx][ny];
                    ans[count]--;
                    ans[++count]++;
                }
            }
        }
    }

    for (int i = 0; i <= 9; ++i) {
        printf("%lld\n", ans[i]);
    }

    return 0;
}
