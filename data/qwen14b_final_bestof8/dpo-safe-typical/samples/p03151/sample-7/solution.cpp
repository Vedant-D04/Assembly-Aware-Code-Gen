#include <cstdio>
#include <vector>
#include <algorithm>

typedef long long ll;

int main() {
    int n;
    scanf("%d", &n);
    std::vector<ll> a(n), b(n);
    ll asum = 0, bsum = 0;
    
    for (int i = 0; i < n; ++i) {
        scanf("%lld", &a[i]);
        asum += a[i];
    }
    
    for (int i = 0; i < n; ++i) {
        scanf("%lld", &b[i]);
        bsum += b[i];
    }
    
    if (asum < bsum) {
        printf("-1\n");
        return 0;
    }
    
    std::vector<ll> need, amari;
    for (int i = 0; i < n; ++i) {
        if (a[i] < b[i]) {
            need.push_back(b[i] - a[i]);
        } else if (a[i] > b[i]) {
            amari.push_back(a[i] - b[i]);
        }
    }
    
    std::sort(amari.begin(), amari.end(), std::greater<ll>());
    
    int ans = 0;
    ll needsum = 0;
    for (ll x : need) {
        needsum += x;
    }
    
    for (ll x : amari) {
        if (needsum > 0) {
            ++ans;
            needsum -= x;
        } else {
            break;
        }
    }
    
    if (needsum > 0) {
        printf("-1\n");
    } else {
        printf("%d\n", ans);
    }
    
    return 0;
}
