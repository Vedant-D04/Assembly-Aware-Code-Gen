#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ll n, m;
    string s, t;
    cin >> n >> m >> s >> t;
    
    ll l = n / __gcd(n, m) * m;
    ll g = __gcd(n, m);
    bool valid = true;
    
    for (size_t i = 0; i < g && valid; ++i) {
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
