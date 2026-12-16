#include <bits/stdc++.h>
using namespace std;

using ll = long long;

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
    
    ll g = gcd(n, m);
    ll l = n / g * m;
    
    if (l / n != s.size() || l / m != t.size()) {
        cout << -1 << '\n';
        return 0;
    }
    
    bool j = true;
    for (ll i = 0; i < g && j; ++i) {
        if (s[i * l / m] != t[i * l / n]) {
            j = false;
        }
    }
    
    if (j) cout << l << '\n';
    else cout << -1 << '\n';
}
