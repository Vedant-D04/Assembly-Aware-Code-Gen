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
//#define ivorysi
using namespace std;
typedef long long int64;
typedef unsigned int u32;
typedef double db;

template<class T>
void read(T &res) {
    res = 0; T f = 1; char c = getchar();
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

void out(int x) {
    if(x < 0) { x = -x; putchar('-'); }
    if(x == 0) { putchar('0'); return; }
    char buffer[12]; // Enough to hold digits of INT_MAX
    int idx = 0;
    while(x > 0) {
        buffer[idx++] = '0' + x % 10;
        x /= 10;
    }
    while(idx > 0) {
        putchar(buffer[--idx]);
    }
}

int N, dp[MAXN], pre[MAXN];
char s[MAXN];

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
    out(dp[N]); enter;
}

int main() {
#ifdef ivorysi
    freopen("f1.in", "r", stdin);
#endif
    Solve();
}
