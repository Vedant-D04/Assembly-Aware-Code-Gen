#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll n;
set<ll> primes;
vector<pair<ll, int>> factors;

void factorize(ll n) {
    for(auto &p : primes) {
        if(n % p == 0) {
            factors.push_back({p, 0});
            while(n % p == 0) {
                n /= p;
                factors.back().second++;
            }
        }
        if(n == 1) break;
    }
    if(n != 1) factors.push_back({n, 1});
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n;
    for(ll i = 2; i * i <= n; i++) {
        if(n % i == 0) primes.insert(i);
    }
    primes.insert(n);
    factorize(n);
    int ans = 0;
    for(auto &[p, e] : factors) {
        ans += e;
    }
    cout << ans;
}
