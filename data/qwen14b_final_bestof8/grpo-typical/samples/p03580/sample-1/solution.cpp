#include <bits/stdc++.h>
#define MAXN 500005
using namespace std;

typedef long long int64;

int N, dp[MAXN], pre[MAXN];
char s[MAXN];

void read(int &res) {
    res = 0; char c = getchar();
    while(c < '0' || c > '9') c = getchar();
    while(c >= '0' && c <= '9') res = res * 10 + c - '0', c = getchar();
}

void out(int x) {
    if(x < 0) putchar('-'), x = -x;
    if(x >= 10) out(x / 10);
    putchar('0' + x % 10);
}

void Solve() {
    read(N);
    scanf("%s", s + 1);
    pre[0] = 0;
    for(int i = 1; i <= N; ++i) {
        if(s[i] == '0') pre[i] = i;
        else pre[i] = pre[i - 1];
    }
    for(int i = 1; i <= N; ++i) {
        dp[i] = dp[i - 1];
        if(s[i] == '1') {
            int a = pre[i];
            if(a == 0) continue;
            int b = pre[a - 1];
            if(b == a - 1) continue;
            dp[i] = max(dp[a - 2] + i - a, dp[i]);
            if(i - a == 1) {
                for(int j = b; j <= a - 2; ++j) {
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
