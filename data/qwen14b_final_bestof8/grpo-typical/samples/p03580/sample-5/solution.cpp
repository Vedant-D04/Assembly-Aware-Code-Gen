#include <bits/stdc++.h>
#define MAXN 500005
using namespace std;

inline void read(int &res) {
    res = 0; int f = 1; char c = getchar();
    while(c < '0' || c > '9') { if(c == '-') f = -1; c = getchar(); }
    while(c >= '0' && c <= '9') { res = res * 10 + c - '0'; c = getchar(); }
    res *= f;
}

inline void print(int x) {
    if(x < 0) { x = -x; putchar('-'); }
    if(x >= 10) { print(x / 10); }
    putchar('0' + x % 10);
}

int N, dp[MAXN], pre[MAXN];
char s[MAXN];

void Solve() {
    read(N);
    scanf("%s", s + 1);
    
    // Precompute prefix sum of positions with tokens
    for(int i = 1; i <= N; ++i) {
        if(s[i] == '0') pre[i] = i;
        else pre[i] = pre[i - 1];
    }
    
    // Dynamic programming to find the maximum number of operations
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
    
    print(dp[N]); putchar('\n');
}

int main() {
    Solve();
    return 0;
}
