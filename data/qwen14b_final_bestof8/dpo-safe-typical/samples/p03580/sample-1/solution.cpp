#include <bits/stdc++.h>
#define MAXN 500005
using namespace std;

int N, dp[MAXN], pre[MAXN];
char s[MAXN];

void out(int x) {
    if (x < 0) {
        putchar('-');
        x = -x;
    }
    char buffer[12];
    int pos = 0;
    do {
        buffer[pos++] = '0' + x % 10;
        x /= 10;
    } while (x > 0);
    while (pos--) {
        putchar(buffer[pos]);
    }
}

void Solve() {
    scanf("%d", &N);
    scanf("%s", s + 1);
    pre[0] = 0;
    for (int i = 1; i <= N; ++i) {
        pre[i] = (s[i] == '0') ? i : pre[i - 1];
    }
    dp[0] = 0;
    for (int i = 1; i <= N; ++i) {
        dp[i] = dp[i - 1];
        if (s[i] == '1') {
            int a = pre[i];
            if (a > 0) {
                int b = pre[a - 1];
                if (b != a - 1) {
                    dp[i] = max(dp[i], dp[a - 2] + i - a);
                    if (i - a == 1) {
                        for (int j = b; j <= a - 2; ++j) {
                            dp[i] = max(dp[i], dp[j] + a - j - 1);
                        }
                    }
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
