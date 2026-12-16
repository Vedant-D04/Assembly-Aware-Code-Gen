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

int N, dp[MAXN], pre[MAXN];
char s[MAXN];

void Solve() {
    scanf("%d", &N);
    scanf("%s", s + 1);
    
    for(int i = 1; i <= N; ++i) {
        if(s[i] == '0') pre[i] = i;
        else pre[i] = pre[i - 1];
    }
    
    for(int i = 3; i <= N; ++i) {
        dp[i] = dp[i - 1];
        if(s[i] == '1') {
            int a = pre[i], b = pre[a - 1];
            if(a > 2 && b != a - 1) {
                dp[i] = max(dp[a - 2] + i - a, dp[i]);
                if(i - a == 1) {
                    for(int j = b; j <= a - 2; ++j) {
                        dp[i] = max(dp[j] + a - j - 1, dp[i]);
                    }
                }
            }
        }
    }
    
    printf("%d\n", dp[N]);
}

int main() {
#ifdef ivorysi
    freopen("f1.in","r",stdin);
#endif
    Solve();
}
