#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
using ll = long long;

// List of small primes up to 100
vector<ll> small_primes = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};

vector<pair<ll, ll>> prime_factorize(ll n) {
    vector<pair<ll, ll>> res;
    
    // Check for small primes
    for (ll p : small_primes) {
        if (n % p == 0) {
            ll ex = 0;
            while (n % p == 0) {
                ex++;
                n /= p;
            }
            res.push_back({p, ex});
        }
    }
    
    // Check for larger primes
    for (ll i = 101; i * i <= n; i += 2) {
        if (n % i == 0) {
            ll ex = 0;
            while (n % i == 0) {
                ex++;
                n /= i;
            }
            res.push_back({i, ex});
        }
    }
    
    // If n is still greater than 1, it is a prime
    if (n > 1) {
        res.push_back({n, 1});
    }
    
    return res;
}

int main() {
    ll N;
    cin >> N;

    int cnt = 0;
    for (auto v : prime_factorize(N)) {
        int n = 1;
        while (v.second - n >= 0) {
            cnt++;
            v.second -= n;
            n++;
        }
    }

    cout << cnt << '\n';
    return 0;
}
