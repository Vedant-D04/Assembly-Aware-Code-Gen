#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcd(ll a, ll b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

ll maxDivisors(ll a, ll b) {
    ll g = gcd(a, b);
    unordered_map<ll, int> primeCount;
    
    // Count prime factors of gcd
    for (ll i = 2; i * i <= g; ++i) {
        while (g % i == 0) {
            primeCount[i]++;
            g /= i;
        }
    }
    if (g > 1) primeCount[g]++;
    
    // The maximum number of divisors we can choose is the number of distinct prime factors
    return primeCount.size();
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll a, b;
    cin >> a >> b;
    
    cout << maxDivisors(a, b);
    
    return 0;
}
