#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500005;
int N, dp[MAXN], pre[MAXN];
char s[MAXN];

inline void read(int &res) {
    char c;
    res = 0;
    while((c = getchar()) < '0' || c > '9');
    do {
        res = res * 10 + (c - '0');
    } while((c = getchar()) >= '0' && c <= '9');
}

int main() {
    read(N);
    scanf("%s", s + 1);
    
    pre[0] = 0;
    for(int i = 1; i <= N; ++i) {
        pre[i] = (s[i] == '1') ? i : pre[i - 1];
    }
    
    dp[0] = 0;
    for(int i = 1; i <= N; ++i) {
        dp[i] = dp[i - 1];
        if(s[i] == '1') {
            if(pre[i] == 0) continue;
            int a = pre[i], b = pre[a - 1];
            if(b == a - 1) continue;
            dp[i] = max(dp[a - 2] + i - a, dp[i]);
            if(i - a == 1) {
                for(int j = b; j <= a - 2; ++j) {
                    dp[i] = max(dp[j] + a - j - 1, dp[i]);
                }
            }
        }
    }
    
    printf("%d\n", dp[N]);
}
