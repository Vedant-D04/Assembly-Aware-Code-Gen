#include<map>
#include<set>
#include<cmath>
#include<queue>
#include<bitset>
#include<math.h>
#include<vector>
#include<string>
#include<stdio.h>
#include<cstring>
#include<iostream>
#include<algorithm>
#define dbg(x) cout<<(#x)<<"="<<x<<endl
#pragma comment(linker, "/STACK:102400000,102400000")
using namespace std;
const int N = 100010;
const int mod = 100000000;
const int MOD1 = 1000000007;
const int MOD2 = 1000000009;
const double EPS = 0.00000001;
typedef long long ll;
const ll MOD = 1000000007;
const int INF = 1000000010;
const ll MAX = 1000000000000;
const double pi = acos(-1.0);
typedef double db;
typedef unsigned long long ull;

int n, a[N], b[N], c[N], sum[N], f[2][3 * N + 10];

void add(int rev, int x, int y) {
    if (x <= 0) return ;
    for (; x <= 3 * n + 10; x += x & -x) f[rev][x] += y;
}
int getsum(int rev, int x) {
    if (x <= 0) return 0;
    int ret = 0;
    for (; x; x -= x & -x) ret += f[rev][x];
    return ret;
}
ll stat(int x) {
    ll ret = 0;
    for (int i = 1; i <= n; i++) {
        sum[i] = sum[i - 1] + (a[i] >= x);
        c[i] = 2 * sum[i] - i + n;
    }
    memset(f, 0, sizeof(f));
    add(0, n, 1);
    for (int i = 1; i <= n; i++) {

        // dbg(c[i]);
        ret += (ll)getsum((i + 1) & 1, c[i] - 1);
        // dbg(ret);
        ret += (ll)getsum( i & 1,   c[i]);
        add(i & 1, c[i], 1);
        // dbg(ret);
    }

    // dbg(x);
    // dbg(ret);
    return ret;
}

int main()
{
    int i, l, r, mid;
    ll k;
    scanf("%d", &n);
    ll sum = 1ll*n * (n + 1) / 2;
    // dbg(sum);
    if (sum % 2 == 0) {
        k = sum / 2;
    }
    else {
        k=sum/2+1;
    }


    for (i = 1; i <= n; i++) scanf("%d", &a[i]), b[i] = a[i];
    sort(b + 1, b + n + 1);
    l = 1; r = n + 1; mid = (l + r) >> 1;
    while (l + 1 < r)
        if (stat(b[mid]) >= k) { l = mid; mid = (l + r) >> 1; }
        else { r = mid; mid = (l + r) >> 1; }
    printf("%d\n", b[l]);
    return 0;
}