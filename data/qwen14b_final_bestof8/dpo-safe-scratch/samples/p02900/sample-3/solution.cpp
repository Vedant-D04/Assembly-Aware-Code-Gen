#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcd(ll a, ll b) {
    while (b != 0) {
        ll t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll A, B;
    cin >> A >> B;
    
    // Compute GCD of A and B
    ll g = gcd(A, B);
    
    // Prime factorize the GCD
    vector<ll> primes;
    for (ll p = 2; p * p <= g; ++p) {
        if (g % p == 0) {
            primes.push_back(p);
            while (g % p == 0) {
                g /= p;
            }
        }
    }
    if (g > 1) {
        primes.push_back(g);
    }
    
    // The answer is the number of distinct prime factors of the GCD
    cout << primes.size() << "\n";
    
    return 0;
}
