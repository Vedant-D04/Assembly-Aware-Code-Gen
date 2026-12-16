#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll power(ll x, ll y) {
    if (y == 0) return 1;
    ll p = power(x, y / 2);
    p = (p * p) % 1000000007;
    if (y % 2) return (x * p) % 1000000007;
    else return p;
}

ll inv(ll x) {
    return power(x, 1000000005);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll n;
    cin >> n;
    if(n == 1){
        cout << 0;
        return 0;
    }
    vector<pair<ll, int>> factors;
    for(ll i = 2; i * i <= n; ++i){
        int cnt = 0;
        while(n % i == 0){
            ++cnt;
            n /= i;
        }
        if(cnt){
            factors.emplace_back(i, cnt);
        }
    }
    if(n > 1){
        factors.emplace_back(n, 1);
    }
    ll ans = 0;
    for(auto &p : factors){
        ll val = p.first;
        int cnt = p.second;
        for(int i = 1; i <= cnt; ++i){
            ans = max(ans, (ll)i + (n / power(val, i)) - 1);
        }
    }
    cout << ans;
}
