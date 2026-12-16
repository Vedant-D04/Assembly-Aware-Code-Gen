#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 1e5 + 10;

int dp[MAXN][MAXN][MAXN];

void preprocess() {
    for (int i = 0; i <= 9; ++i) {
        for (int j = 0; j <= 9; ++j) {
            for (int k = 0; k <= 9; ++k) {
                dp[i][j][k] = 0;
            }
        }
    }

    dp[0][0][0] = 1;
}

int main() {
    preprocess();

    int H, W, N;
    cin >> H >> W >> N;

    vector<pair<int, int>> cells(N);
    for (int i = 0; i < N; ++i) {
        cin >> cells[i].first >> cells[i].second;
    }

    for (auto& cell : cells) {
        int r = cell.first - 1, c = cell.second - 1;
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) continue;
                int nr = r + dr, nc = c + dc;
                if (nr >= 0 && nr < H && nc >= 0 && nc < W) {
                    for (int i = 0; i <= 9; ++i) {
                        for (int j = 0; j <= 9; ++j) {
                            for (int k = 0; k <= 9; ++k) {
                                dp[i][j][k] += dp[i][j][k];
                                dp[i][j][k] %= MOD;
                                dp[i + dr][j + dc][k] += dp[i][j][k];
                                dp[i + dr][j + dc][k] %= MOD;
                            }
                        }
                    }
                }
            }
        }
    }

    for (int i = 0; i <= 9; ++i) {
        for (int j = 0; j <= 9; ++j) {
            cout << dp[i][j][9] << " ";
        }
        cout << endl;
    }

    return 0;
}
