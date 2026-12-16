#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W, N;
    cin >> H >> W >> N;
    int sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    // Convert directions to coordinate changes
    vector<pair<int, int>> dir = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    map<char, pair<int, int>> moveMap = {{'L', dir[0]}, {'R', dir[1]}, {'U', dir[2]}, {'D', dir[3]}};

    // Function to check if a position is within the grid
    auto isValid = [&](int r, int c) {
        return r >= 1 && r <= H && c >= 1 && c <= W;
    };

    // DP table to store the reachable states
    // dp[i][j][k] = true if the piece can be at position (i, j) after step k
    vector<vector<vector<bool>>> dp(H + 1, vector<vector<bool>>(W + 1, vector<bool>(N + 1)));

    // Initial position
    dp[sr][sc][0] = true;

    for (int k = 0; k < N; ++k) {
        char takashiMove = S[k];
        char aokiMove = T[k];

        for (int r = 1; r <= H; ++r) {
            for (int c = 1; c <= W; ++c) {
                if (dp[r][c][k]) {
                    // Takashi moves
                    if (takashiMove != 'N') {
                        int nr = r + moveMap[takashiMove].first;
                        int nc = c + moveMap[takashiMove].second;
                        if (isValid(nr, nc)) {
                            dp[nr][nc][k + 1] = true;
                        }
                    }

                    // Takashi does not move
                    dp[r][c][k + 1] = true;

                    // Aoki moves
                    if (aokiMove != 'N') {
                        int nr = r + moveMap[aokiMove].first;
                        int nc = c + moveMap[aokiMove].second;
                        if (isValid(nr, nc)) {
                            dp[nr][nc][k + 1] = true;
                        }
                    }

                    // Aoki does not move
                    dp[r][c][k + 1] = true;
                }
            }
        }
    }

    // Check if any position is reachable after N steps
    bool canStay = false;
    for (int r = 1; r <= H; ++r) {
        for (int c = 1; c <= W; ++c) {
            if (dp[r][c][N]) {
                canStay = true;
                break;
            }
        }
        if (canStay) break;
    }

    cout << (canStay ? "YES" : "NO") << "\n";
    return 0;
}
