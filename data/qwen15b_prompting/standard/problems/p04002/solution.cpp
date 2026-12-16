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
}

int main() {
    int H, W, N;
    cin >> H >> W >> N;

    vector<pair<int, int>> positions(N);
    for (int i = 0; i < N; ++i) {
        cin >> positions[i].first >> positions[i].second;
    }

    preprocess();

    for (int i = 0; i < N; ++i) {
        int x = positions[i].first - 1;
        int y = positions[i].second - 1;
        for (int j = 0; j < 3; ++j) {
            for (int k = 0; k < 3; ++k) {
                if ((x + j >= 0 && x + j < H) && (y + k >= 0 && y + k < W)) {
                    dp[x + j][y + k][positions[i].first % 10]++;
                    dp[x + j][y + k][(positions[i].second + 1) % 10]++;
                    dp[x + j][y + k][(positions[i].second + 2) % 10]++;
                    dp[x + j][(positions[i].first + 1) % 10][positions[i].second % 10]++;
                    dp[x + j][(positions[i].first + 1) % 10][(positions[i].second + 1) % 10]++;
                    dp[x + j][(positions[i].first + 1) % 10][(positions[i].second + 2) % 10]++;
                    dp[x + j][(positions[i].first + 2) % 10][positions[i].second % 10]++;
                    dp[x + j][(positions[i].first + 2) % 10][(positions[i].second + 1) % 10]++;
                    dp[x + j][(positions[i].first + 2) % 10][(positions[i].second + 2) % 10]++;
                }
            }
        }
    }

    for (int i = 0; i <= 9; ++i) {
        for (int j = 0; j <= 9; ++j) {
            for (int k = 0; k <= 9; ++k) {
                cout << dp[i][j][k] << " ";
            }
            cout << endl;
        }
    }

    return 0;
}
