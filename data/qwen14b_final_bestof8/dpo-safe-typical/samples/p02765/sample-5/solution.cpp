#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll N, R;
    cin >> N >> R;

    // Calculate the adjustment factor: 100 * max(0, 10 - N)
    ll adjustment = (10 - N) * (N < 10) * 100;

    ll ans = R + adjustment;
    cout << ans << '\n';

    return 0;
}
