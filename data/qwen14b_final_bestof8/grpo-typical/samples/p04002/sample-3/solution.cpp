#include <iostream>
#include <vector>

using namespace std;

int main() {
    long long H, W, N;
    cin >> H >> W >> N;

    if (N == 0) {
        for (int i = 0; i <= 9; ++i) {
            cout << (i == 0 ? (H - 2) * (W - 2) : 0) << endl;
        }
        return 0;
    }

    vector<vector<bool>> grid(H + 5, vector<bool>(W + 5));
    for (int i = 0; i < N; ++i) {
        int a, b;
        cin >> a >> b;
        grid[a][b] = true;
    }

    vector<long long> ans(10, 0);
    for (int i = 1; i <= H - 2; ++i) {
        for (int j = 1; j <= W - 2; ++j) {
            int black_count = 0;
            for (int x = 0; x < 3; ++x) {
                for (int y = 0; y < 3; ++y) {
                    if (grid[i + x][j + y]) {
                        ++black_count;
                    }
                }
            }
            ++ans[black_count];
        }
    }

    for (int i = 0; i <= 9; ++i) {
        cout << ans[i] << endl;
    }

    return 0;
}
