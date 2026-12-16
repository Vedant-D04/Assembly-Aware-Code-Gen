#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

map<ll, int> prime_factorize(ll n) {
    map<ll, int> mp;
    for (ll i = 2; i * i <= n; ++i) {
        while (n % i == 0) {
            ++mp[i];
            n /= i;
        }
    }
    if (n != 1) mp[n]++;
    return mp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll A, B;
    cin >> A >> B;
    auto pa = prime_factorize(A);
    auto pb = prime_factorize(B);
    map<ll, int> common;
    for(auto &p : pa){
        if(pb.count(p.first)){
            common[p.first] = min(p.second, pb[p.first]);
        }
    }
    int ans = 0;
    for(auto &c : common){
        ans += c.second;
    }
    cout << ans;
}
