#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll gcd(ll x, ll y) { return (x % y) ? gcd(y, x % y) : y; }

int main() {
    ll n, m;
    string s, t;
    cin >> n >> m >> s >> t;
    ll l = n / gcd(n, m) * m;
    ll g = gcd(n, m);
    bool j = true;
    for (ll i = 0; i < g && j; ++i) {
        if (s[i * l / m] != t[i * l / n]) j = false;
    }
    cout << (j ? l : -1) << '\n';
}
