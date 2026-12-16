#include <cstdio>
#include <cstring>

#define MAXN 500005

int N;
char s[MAXN];
int pre[MAXN];
int dp[MAXN];

void solve() {
    scanf("%d", &N);
    scanf("%s", s + 1);

    // Precompute prefix array
    for (int i = 1; i <= N; ++i) {
        if (s[i] == '0') pre[i] = i;
        else pre[i] = pre[i - 1];
    }

    // Dynamic programming to find the maximum number of operations
    for (int i = 1; i <= N; ++i) {
        dp[i] = dp[i - 1];
        if (s[i] == '1') {
            int a = pre[i];
            if (a == 0) continue;
            int b = pre[a - 1];
            if (b == a - 1) continue;

            dp[i] = dp[a - 2] + (i - a);
            if (i - a == 1) {
                for (int j = b; j <= a - 2; ++j) {
                    dp[i] = (dp[j] + (a - j - 1) > dp[i]) ? dp[j] + (a - j - 1) : dp[i];
                }
            }
        }
    }
    printf("%d\n", dp[N]);
}

int main() {
    solve();
    return 0;
}
