#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 100005;
const int MAXH = 1000000000;
const int MAXW = 1000000000;

int h, w, n;
int X, Y;
long long ans[11];
bool grid[MAXH + 1][MAXW + 1];

int main() {
    cin >> h >> w >> n;
    ans[0] = 1LL * (h - 2) * (w - 2);

    for (int i = 1; i <= n; ++i) {
        cin >> X >> Y;
        for (int j = 0; j < 3; ++j) {
            int r = X + j;
            if (r >= 3 && r <= h) {
                for (int k = 0; k < 3; ++k) {
                    int c = Y + k;
                    if (c >= 3 && c <= w) {
                        if (grid[r][c]) {
                            --ans[1];
                        } else {
                            ++ans[1];
                        }
                        grid[r][c] = !grid[r][c];
                    }
                }
            }
        }
    }

    for (int i = 1; i <= 9; ++i) {
        ans[i] = 0;
    }

    for (int i = 3; i <= h; ++i) {
        for (int j = 3; j <= w; ++j) {
            int count = grid[i-2][j-2] + grid[i-2][j-1] + grid[i-2][j] +
                       grid[i-1][j-2] + grid[i-1][j-1] + grid[i-1][j] +
                       grid[i][j-2] + grid[i][j-1] + grid[i][j];
            ++ans[count];
        }
    }

    for (int i = 0; i <= 9; ++i) {
        cout << ans[i] << endl;
    }

    return 0;
}
