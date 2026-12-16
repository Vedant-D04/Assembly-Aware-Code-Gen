#include <iostream>
#include <vector>
#include <unordered_map>

const int MOD = 1e9 + 7;
const int MAXN = 1e5 + 10;

int dp[MAXN][MAXN][MAXN];
int prefixSum[MAXN][MAXN][MAXN];

void preprocess() {
    for (int i = 0; i <= 9; ++i) {
        for (int j = 0; j <= 9; ++j) {
            for (int k = 0; k <= 9; ++k) {
                dp[i][j][k] = 0;
                prefixSum[i][j][k] = 0;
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

    // Calculate prefix sums
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            for (int k = 0; k < 10; ++k) {
                prefixSum[i][j][k] += dp[i][j][k];
                if (i > 0) prefixSum[i][j][k] += prefixSum[i - 1][j][k];
                if (j > 0) prefixSum[i][j][k] += prefixSum[i][j - 1][k];
                if (i > 0 && j > 0) prefixSum[i][j][k] -= prefixSum[i - 1][j - 1][k];
            }
        }
    }

    // Calculate the number of subrectangles containing exactly j black cells
    unordered_map<int, long long> counts;
    for (int i = 0; i < N; ++i) {
        int x = positions[i].first - 1;
        int y = positions[i].second - 1;
        for (int j = 0; j < 3; ++j) {
            for (int k = 0; k < 3; ++k) {
                if ((x + j >= 0 && x + j < H) && (y + k >= 0 && y + k < W)) {
                    int count = 0;
                    count += prefixSum[x + j][y + k][positions[i].first % 10];
                    count += prefixSum[x + j][y + k][(positions[i].second + 1) % 10];
                    count += prefixSum[x + j][y + k][(positions[i].second + 2) % 10];
                    count += prefixSum[x + j][(positions[i].first + 1) % 10][positions[i].second % 10];
                    count += prefixSum[x + j][(positions[i].first + 1) % 10][(positions[i].second + 1) % 10];
                    count += prefixSum[x + j][(positions[i].first + 1) % 10][(positions[i].second + 2) % 10];
                    count += prefixSum[x + j][(positions[i].first + 2) % 10][positions[i].second % 10];
                    count += prefixSum[x + j][(positions[i].first + 2) % 10][(positions[i].second + 1) % 10];
                    count += prefixSum[x + j][(positions[i].first + 2) % 10][(positions[i].second + 2) % 10];
                    count -= prefixSum[x + j - 1][y + k][positions[i].first % 10];
                    count -= prefixSum[x + j - 1][y + k][(positions[i].second + 1) % 10];
                    count -= prefixSum[x + j - 1][y + k][(positions[i].second + 2) % 10];
                    count -= prefixSum[x + j - 1][(positions[i].first + 1) % 10][positions[i].second % 10];
                    count -= prefixSum[x + j - 1][(positions[i].first + 1) % 10][(positions[i].second + 1) % 10];
                    count -= prefixSum[x + j - 1][(positions[i].first + 1) % 10][(positions[i].second + 2) % 10];
                    count -= prefixSum[x + j - 1][(positions[i].first + 2) % 10][positions[i].second % 10];
                    count -= prefixSum[x + j - 2][y + k][positions[i].first % 10];
                    count -= prefixSum[x + j - 2][y + k][(positions[i].second + 1) % 10];
                    count -= prefixSum[x + j - 2][y + k][(positions[i].second + 2) % 10];
                    count -= prefixSum[x + j - 2][(positions[i].first + 1) % 10][positions[i].second % 10];
                    count -= prefixSum[x + j - 2][(positions[i].first + 1) % 10][(positions[i].second + 1) % 10];
                    count -= prefixSum[x + j - 2][(positions[i].first + 1) % 10][(positions[i].second + 2) % 10];
                    count -= prefixSum[x + j - 2][(positions[i].first + 2) % 10][positions[i].second % 10];
                    count %= MOD;
                    counts[count]++;
                }
            }
        }
    }

    // Print the results
    for (int j = 0; j < 10; ++j) {
        cout << counts[j] << " ";
    }
    cout << endl;

    return 0;
}
