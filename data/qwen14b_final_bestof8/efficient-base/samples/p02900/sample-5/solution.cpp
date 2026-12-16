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

    ll G = gcd(A, B);
    ll ans = 0;

    // Count the number of prime factors in G
    for (ll p = 2; p * p <= G; ++p) {
        if (G % p == 0) {
            ++ans;
            while (G % p == 0) {
                G /= p;
            }
        }
    }
    if (G > 1) {
        ++ans;
    }

    cout << ans << '\n';

    return 0;
}
