#include <bits/stdc++.h>
using namespace std;

#define ll long long

ll gcd(ll a, ll b) {
    while (b != 0) {
        ll temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll n, m;
    string s, t;
    cin >> n >> m >> s >> t;
    
    ll lcm = (n * m) / gcd(n, m);
    ll g = gcd(n, m);
    
    bool match = true;
    for (ll i = 0; i < g && match; ++i) {
        if (s[i * (lcm / m)] != t[i * (lcm / n)]) {
            match = false;
        }
    }
    
    if (match) {
        cout << lcm << '\n';
    } else {
        cout << -1 << '\n';
    }
    
    return 0;
}
