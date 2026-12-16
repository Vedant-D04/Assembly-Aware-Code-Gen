#include <iostream>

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
        ans = max(ans, a + (k / 2) * (b - a) + (k % 2));
    }
    cout << ans << '\n';

    return 0;
}
