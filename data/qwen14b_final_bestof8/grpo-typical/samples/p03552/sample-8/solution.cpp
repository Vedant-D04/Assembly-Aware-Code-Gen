#include <algorithm>
#include <utility>
#include <queue>
#include <string>
using namespace std;
typedef pair<int, int> P;
typedef priority_queue<int> PQ;

#define _CRT_SECURE_NO_WARNINGS

int N, Z, W;
int a[2010];
int ans = 0;
int dp[2010][2002][2] = {};

int Score(int now, int p, bool Xturn) {
    if (dp[now][p][Xturn] != -1) {
        return dp[now][p][Xturn];
    }
    int r;
    if (Xturn) {
        r = 0;
        for (int i = 1; i <= N - now; i++) {
            r = max(r, Score(now + i, now + i - 1, false));
        }
        r = max(r, abs(a[N] - a[p]));
    } else {
        r = 1000000010;
        for (int i = 1; i <= N - now; i++) {
            r = min(r, Score(now + i, now + i - 1, true));
        }
        r = min(r, abs(a[N] - a[p]));
    }
    return dp[now][p][Xturn] = r;
}

int main() {
    scanf("%d %d %d", &N, &Z, &W);
    for (int i = 1; i <= N; i++) {
        scanf("%d", &a[i]);
    }

    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N + 1; j++) {
            dp[j][i][0] = -1;
            dp[j][i][1] = -1;
        }
    }

    ans = abs(W - a[N]);
    for (int i = 1; i <= N - 1; i++) {
        ans = max(ans, Score(1 + i, i, false));
    }
    printf("%d\n", ans);
    return 0;
}
