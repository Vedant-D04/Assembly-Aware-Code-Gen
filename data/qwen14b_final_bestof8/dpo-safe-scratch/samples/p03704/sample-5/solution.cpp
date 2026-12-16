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

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll D;
    cin >> D;
    ll ans = 0;

    // We limit the search space for N to be between 1 and 1e18.
    // If N has more than 18 digits, then rev(N) will have less digits,
    // which means rev(N) cannot be equal to N + D where D < 1e9.
    for (ll N = 1; N <= 1e18; ++N) {
        if (rev(N) == N + D) {
            ans++;
        }
    }

    cout << ans << '\n';

    return 0;
}
