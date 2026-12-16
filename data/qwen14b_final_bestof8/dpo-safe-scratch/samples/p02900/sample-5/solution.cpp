#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcd(ll a, ll b) {
    while (b) {
        ll t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll a, b;
    cin >> a >> b;
    ll g = gcd(a, b);
    map<ll, int> prime_factor;
    for (ll i = 2; i * i <= g; ++i){
        while(g % i == 0){
            prime_factor[i]++;
            g /= i;
        }
    }
    if (g > 1) prime_factor[g]++;
    cout << prime_factor.size();
}
