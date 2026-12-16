#include <iostream>

using ll = long long;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);

    ll k, a, b;
    std::cin >> k >> a >> b;

    ll ans = k + 1;
    if (a < b && k >= a) {
        k -= a - 1;
        ll div = k / 2;
        ll mod = k % 2;
        ans = a + div * (b - a) + mod;
    }

    std::cout << ans << '\n';
}
