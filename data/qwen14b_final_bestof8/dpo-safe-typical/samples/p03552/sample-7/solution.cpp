#include <cstdio>
#include <algorithm>
#include <climits>

using namespace std;

const int MAXN = 2010;
const int INF = INT_MAX / 2;

int N, Z, W;
int a[MAXN];
int dp[MAXN][MAXN];

int main() {
    scanf("%d %d %d", &N, &Z, &W);
    for (int i = 1; i <= N; ++i) {
        scanf("%d", &a[i]);
    }

    // Initialize dp array
    for (int i = 1; i <= N; ++i) {
        dp[N][i] = abs(a[N] - a[i]);
    }

    // Fill dp array
    for (int i = N - 1; i >= 1; --i) {
        for (int j = i; j <= N; ++j) {
            if ((j - i) & 1) { // X's turn
                dp[i][j] = 0;
                for (int k = i; k < j; ++k) {
                    dp[i][j] = max(dp[i][j], dp[k + 1][j]);
                }
                dp[i][j] = max(dp[i][j], abs(a[j] - a[i]));
            } else { // Y's turn
                dp[i][j] = INF;
                for (int k = i; k < j; ++k) {
                    dp[i][j] = min(dp[i][j], dp[k + 1][j]);
                }
                dp[i][j] = min(dp[i][j], abs(a[j] - a[i]));
            }
        }
    }

    printf("%d\n", dp[1][N]);

    return 0;
}
