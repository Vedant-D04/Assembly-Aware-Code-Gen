#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500005;

int N;
int dp[MAXN], pre[MAXN];
char s[MAXN];

void Solve() {
    cin >> N >> s + 1;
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
            dp[i] = max(dp[a - 2] + i - a, dp[i]);
            if (i - a == 1) {
                for (int j = b; j <= a - 2; ++j) {
                    dp[i] = max(dp[j] + a - j - 1, dp[i]);
                }
            }
        }
    }
    cout << dp[N] << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Solve();
}
