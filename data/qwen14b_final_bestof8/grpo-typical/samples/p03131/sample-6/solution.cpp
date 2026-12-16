#include <iostream>
#include <algorithm>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll k, a, b;
    cin >> k >> a >> b;

    ll ans = k + 1;
    if (a < b && k >= a) {
        k -= a - 1;
        // Calculate (k / 2) * (b - a) + (k % 2) without using division and multiplication
        ll half_k = k >> 1;  // Equivalent to k / 2
        ll remainder_k = k & 1;  // Equivalent to k % 2
        ans = max(ans, a + half_k * (b - a) + remainder_k);
    }
    cout << ans << '\n';

    return 0;
}
