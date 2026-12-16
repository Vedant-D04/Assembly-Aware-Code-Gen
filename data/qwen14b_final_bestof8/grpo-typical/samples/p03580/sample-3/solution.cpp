#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500005;
int N, dp[MAXN], pre[MAXN];
char s[MAXN];

void read(int &res) {
    res = 0; bool neg = false; char c;
    while ((c = getchar()) < '0' || c > '9') if (c == '-') neg = true;
    while (c >= '0' && c <= '9') res = res * 10 + c - '0', c = getchar();
    if (neg) res = -res;
}

void out(int x) {
    if (x == 0) { putchar('0'); return; }
    if (x < 0) { putchar('-'); x = -x; }
    char buffer[12]; int idx = 0;
    while (x > 0) buffer[idx++] = x % 10 + '0', x /= 10;
    while (idx--) putchar(buffer[idx]);
}

void Solve() {
    read(N);
    scanf("%s", s + 1);
    pre[0] = 0;
    for (int i = 1; i <= N; ++i) {
        if (s[i] == '0') pre[i] = i;
        else pre[i] = pre[i - 1];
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
    return 0;
}
