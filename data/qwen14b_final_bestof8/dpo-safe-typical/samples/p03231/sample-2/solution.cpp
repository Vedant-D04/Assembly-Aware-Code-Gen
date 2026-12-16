#include <bits/stdc++.h>
using namespace std;

ll gcd(ll x, ll y) {
    while (y != 0) {
        ll temp = y;
        y = x % y;
        x = temp;
    }
    return x;
}

int main() {
    ll n, m;
    string s, t;
    cin >> n >> m >> s >> t;
    
    ll l = (n / gcd(n, m)) * m;
    ll g = gcd(n, m);
    
    bool j = true;
    for (ll i = 0; i < g && j; ++i) {
        if (s[i * l / m] != t[i * l / n]) {
            j = false;
        }
    }
    
    if (j) {
        cout << l << '\n';
    } else {
        cout << -1 << '\n';
    }
}
