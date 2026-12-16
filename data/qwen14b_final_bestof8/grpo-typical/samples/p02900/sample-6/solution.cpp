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

ll prime_count(ll n) {
    ll count = 0;
    for (ll p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            count++;
            while (n % p == 0) {
                n /= p;
            }
        }
    }
    if (n > 1) {
        count++;
    }
    return count;
}

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);

    ll a, b;
    cin >> a >> b;
    ll g = gcd(a, b);
    cout << prime_count(g) + 1 << '\n';

    return 0;
}
