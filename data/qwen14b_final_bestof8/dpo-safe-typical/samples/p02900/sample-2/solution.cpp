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

ll countDivisors(ll n) {
    ll res = 1;
    for (ll p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            int num = 0;
            while (n % p == 0) {
                ++num;
                n /= p;
            }
            res *= (num + 1);
        }
    }
    if (n > 1) res *= 2;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll a, b;
    cin >> a >> b;
    ll g = gcd(a, b);
    cout << countDivisors(g) / 2 << '\n';
}
