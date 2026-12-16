#include <iostream>
#include <vector>

using namespace std;

int main() {
    int H, W, N;
    cin >> H >> W >> N;
    int sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    vector<vector<int>> dp(H + 1, vector<int>(W + 1));
    dp[sr][sc] = 1;

    for (int i = 0; i < N; ++i) {
        int r = sr, c = sc;
        if (S[i] == 'L') --c;
        else if (S[i] == 'R') ++c;
        else if (S[i] == 'U') --r;
        else ++r;

        if (r < 1 || r > H || c < 1 || c > W) continue;

        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) continue;
                int nr = r + dr, nc = c + dc;
                if (nr < 1 || nr > H || nc < 1 || nc > W) continue;
                dp[nr][nc] += dp[r][c];
            }
        }
    }

    cout << (dp[H][W] > 0 ? "YES" : "NO") << endl;

    return 0;
}
