#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll gcd(ll a, ll b) {
    while (b != 0) {
        ll temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int main() {
    ll n, m;
    string s, t;
    cin >> n >> m >> s >> t;
    ll l = n / gcd(n, m) * m;
    ll g = gcd(n, m);
    bool valid = true;
    for (ll i = 0; i < g && valid; ++i) {
        if (s[i * l / m] != t[i * l / n]) {
            valid = false;
        }
    }
    if (valid) {
        cout << l << '\n';
    } else {
        cout << -1 << '\n';
    }
}
