#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcd(ll a, ll b) {
    while (b) {
        ll t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll A, B;
    cin >> A >> B;

    ll g = gcd(A, B);
    int ans = 0;

    for (ll i = 2; i * i <= g; ++i) {
        if (g % i == 0) {
            ++ans;
            while (g % i == 0) {
                g /= i;
            }
        }
    }
    if (g > 1) {
        ++ans;
    }

    cout << ans + 1 << '\n'; // +1 for the divisor 1
    return 0;
}
