#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    ll k, a, b;
    cin >> k >> a >> b;
    
    ll ans = k + 1;
    if (a < b && k >= a) {
        k -= a - 1;
        ans = max(ans, a + k / 2 * (b - a) + k % 2);
    }
    cout << ans << '\n';
}
