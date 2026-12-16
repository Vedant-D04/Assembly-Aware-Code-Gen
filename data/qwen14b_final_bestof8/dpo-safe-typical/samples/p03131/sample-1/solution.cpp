#include <iostream>
using namespace std;

typedef long long ll;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    
    ll k, a, b;
    cin >> k >> a >> b;
    
    ll ans = k + 1;
    
    if (k >= a && b > a) {
        k -= a - 1;
        ll q = k / 2;
        ll r = k % 2;
        ans = max(ans, a + q * (b - a) + r);
    }
    
    cout << ans << '\n';
    
    return 0;
}
