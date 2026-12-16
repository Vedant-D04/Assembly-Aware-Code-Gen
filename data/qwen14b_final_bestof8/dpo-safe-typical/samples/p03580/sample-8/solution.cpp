#include <bits/stdc++.h>
#define fi first
#define se second
#define pii pair<int,int>
#define mp make_pair
#define pb push_back
#define space putchar(' ')
#define enter putchar('\n')
#define MAXN 500005
#define eps 1e-10
using namespace std;
typedef long long int64;
typedef unsigned int u32;
typedef double db;

int N, dp[MAXN], pre[MAXN];
char s[MAXN];

inline void read(int &res) {
    res = 0; int f = 1; char c = getchar();
    while(c < '0' || c > '9') {
        if(c == '-') f = -1;
        c = getchar();
    }
    while(c >= '0' && c <= '9') {
        res = res * 10 + c - '0';
        c = getchar();
    }
    res *= f;
}

void Solve() {
    read(N);
    scanf("%s", s + 1);
    for(int i = 1; i <= N; ++i) {
        if(s[i] == '0') pre[i] = i;
        else pre[i] = pre[i - 1];
    }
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
    if(dp[N] < 0) {
        putchar('-');
        dp[N] = -dp[N];
    }
    if(dp[N] >= 1000) {
        putchar(48 + (dp[N] >> 10));
        dp[N] &= 1023;
    }
    if(dp[N] >= 100) {
        putchar(48 + (dp[N] >> 7));
        dp[N] &= 127;
    }
    if(dp[N] >= 10) {
        putchar(48 + (dp[N] >> 3));
        dp[N] &= 7;
    }
    putchar(48 + dp[N]);
    putchar('\n');
}

int main() {
    Solve();
}
