#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500005;
int N, dp[MAXN], pre[MAXN];
char s[MAXN];

void out(int x) {
    if (x < 0) {
        putchar('-');
        x = -x;
    }
    char buf[12];
    int len = 0;
    do {
        buf[len++] = '0' + x % 10;
        x /= 10;
    } while (x);
    while (len--) putchar(buf[len]);
}

void Solve() {
    scanf("%d", &N);
    scanf("%s", s + 1);
    pre[0] = 0;
    for (int i = 1; i <= N; ++i) {
        pre[i] = s[i] == '1' ? i : pre[i - 1];
    }
    dp[0] = 0;
    for (int i = 1; i <= N; ++i) {
        dp[i] = dp[i - 1];
        if (s[i] == '1') {
            int a = pre[i];
            if (a == 0) continue;
            int b = pre[a - 1];
            if (b == a - 1) continue;
            dp[i] = max(dp[a - 2] + i - a, dp[i]);
            if (i - a == 1) {
                for (int j = b; j <= a - 2; ++j) {
                    dp[i] = max(dp[j] + a - j - 1, dp[i]);
                }
            }
        }
    }
    out(dp[N]);
    putchar('\n');
}

int main() {
    Solve();
}
