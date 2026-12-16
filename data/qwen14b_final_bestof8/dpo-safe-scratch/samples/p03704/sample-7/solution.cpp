#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll rev(ll n) {
    ll res = 0;
    while (n > 0) {
        res = res * 10 + n % 10;
        n /= 10;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll D;
    cin >> D;
    
    ll ans = 0;
    for (ll i = 1; i <= 1e9 - D; ++i) {
        if (rev(i) == i + D) {
            ++ans;
        }
    }
    
    cout << ans << '\n';
    
    return 0;
}
