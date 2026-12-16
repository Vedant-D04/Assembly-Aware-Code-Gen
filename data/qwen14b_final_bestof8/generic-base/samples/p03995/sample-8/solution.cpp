#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

int main() {
    int R, C, N;
    cin >> R >> C >> N;

    vector<vector<int>> grid(R + 1, vector<int>(C + 1, -1));

    for (int i = 0; i < N; ++i) {
        int r, c, a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }

    vector<vector<long long>> parity(R + 1, vector<long long>(C + 1));

    for (int r = 1; r <= R; ++r) {
        for (int c = 1; c <= C; ++c) {
            if (grid[r][c] != -1) {
                parity[r][c] = grid[r][c];
            } else {
                parity[r][c] = (parity[r - 1][c] + parity[r][c - 1] - parity[r - 1][c - 1]) % 2;
                if (parity[r][c] < 0) parity[r][c] += 2;
            }
        }
    }

    for (int r = 1; r <= R; ++r) {
        for (int c = 1; c <= C; ++c) {
            if (grid[r][c] != -1 && (grid[r][c] + parity[r - 1][c - 1]) % 2 != parity[r][c]) {
                cout << "No" << endl;
                return 0;
            }
        }
    }

    cout << "Yes" << endl;
    return 0;
}
