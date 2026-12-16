#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcd(ll a, ll b) {
    while (b != 0) {
        ll t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll a, b;
    cin >> a >> b;

    ll g = gcd(a, b);
    int count = 0;

    for (ll p = 2; p * p <= g; ++p) {
        if (g % p == 0) {
            ++count;
            while (g % p == 0) {
                g /= p;
            }
        }
    }

    if (g > 1) {
        ++count;
    }

    cout << count + 1 << '\n';

    return 0;
}
