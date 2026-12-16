#include <cstdio>
#include <cstring>
#include <algorithm>

#define MAXN 500005

int N;
int dp[MAXN], pre[MAXN];
char s[MAXN];

void out(int x) {
    if (x < 0) {
        putchar('-');
        x = -x;
    }
    char buf[12];
    int len = 0;
    do {
        buf[len++] = x % 10 + '0';
        x /= 10;
    } while (x > 0);
    while (len--) putchar(buf[len]);
    putchar('\n');
}

void Solve() {
    scanf("%d", &N);
    scanf("%s", s + 1);

    for (int i = 1; i <= N; ++i) {
        if (s[i] == '0') pre[i] = i;
        else pre[i] = pre[i - 1];
    }

    for (int i = 1; i <= N; ++i) {
        dp[i] = dp[i - 1];
        if (s[i] == '1') {
            if (pre[i] == 0) continue;
            int a = pre[i], b = pre[a - 1];
            if (b == a - 1) continue;
            dp[i] = std::max(dp[a - 2] + i - a, dp[i]);
            if (i - a == 1) {
                for (int j = b; j <= a - 2; ++j) {
                    dp[i] = std::max(dp[j] + a - j - 1, dp[i]);
                }
            }
        }
    }

    out(dp[N]);
}

int main() {
    Solve();
    return 0;
}
