#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int H, W, N;
    cin >> H >> W >> N;
    int sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    vector<vector<int>> grid(H, vector<int>(W, 0));
    grid[sr - 1][sc - 1] = 1; // Place the piece at (sr-1, sc-1)

    bool canMove = true;
    for (int i = 0; i < N; ++i) {
        if (S[i] == 'L') {
            for (int j = 0; j < W && canMove; ++j) {
                if (grid[sr - 1][j] == 1) {
                    --grid[sr - 1][j];
                    break;
                }
            }
        } else if (S[i] == 'R') {
            for (int j = W - 1; j >= 0 && canMove; --j) {
                if (grid[sr - 1][j] == 1) {
                    ++grid[sr - 1][j];
                    break;
                }
            }
        } else if (S[i] == 'U') {
            for (int j = 0; j < H && canMove; ++j) {
                if (grid[j][sc - 1] == 1) {
                    --grid[j][sc - 1];
                    break;
                }
            }
        } else if (S[i] == 'D') {
            for (int j = H - 1; j >= 0 && canMove; --j) {
                if (grid[j][sc - 1] == 1) {
                    ++grid[j][sc - 1];
                    break;
                }
            }
        }

        if (!canMove) {
            break;
        }

        if (T[i] == 'L') {
            for (int j = 0; j < W && canMove; ++j) {
                if (grid[sr - 1][j] == 1) {
                    --grid[sr - 1][j];
                    break;
                }
            }
        } else if (T[i] == 'R') {
            for (int j = W - 1; j >= 0 && canMove; --j) {
                if (grid[sr - 1][j] == 1) {
                    ++grid[sr - 1][j];
                    break;
                }
            }
        } else if (T[i] == 'U') {
            for (int j = 0; j < H && canMove; ++j) {
                if (grid[j][sc - 1] == 1) {
                    --grid[j][sc - 1];
                    break;
                }
            }
        } else if (T[i] == 'D') {
            for (int j = H - 1; j >= 0 && canMove; --j) {
                if (grid[j][sc - 1] == 1) {
                    ++grid[j][sc - 1];
                    break;
                }
            }
        }

        if (!canMove) {
            break;
        }
    }

    if (canMove) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }

    return 0;
}
