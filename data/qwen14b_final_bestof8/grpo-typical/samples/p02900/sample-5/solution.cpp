#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

vector<pair<ll, int>> prime(ll n) {
    vector<pair<ll, int>> res;
    for (ll p = 2; p * p <= n; ++p) {
        if (n % p != 0) continue;
        int num = 0;
        for (; n % p == 0; n /= p) ++num;
        res.push_back({p, num});
    }
    if (n != 1) res.push_back({n, 1});
    return res;
}

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    
    ll a, b; cin >> a >> b;
    ll g = __gcd(a, b);
    auto p = prime(g);
    cout << p.size() + 1 << '\n';
    
    return 0;
}
