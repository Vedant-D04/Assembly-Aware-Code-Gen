#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// Optimized gcd function using bitwise operations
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
    cin.tie(0);

    ll n, m;
    string s, t;
    cin >> n >> m >> s >> t;

    ll lcm = (n * m) / gcd(n, m);
    ll g = gcd(n, m);

    bool isGoodString = true;
    for (ll i = 0; i < g; ++i) {
        if (s[i * lcm / m] != t[i * lcm / n]) {
            isGoodString = false;
            break;
        }
    }

    if (isGoodString) {
        cout << lcm << '\n';
    } else {
        cout << -1 << '\n';
    }

    return 0;
}
