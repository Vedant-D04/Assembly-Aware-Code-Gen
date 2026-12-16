#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Precompute primes up to a certain limit
const int LIMIT = 1000000;
bool is_prime[LIMIT + 1];
vector<ll> primes;

void sieve() {
    fill(is_prime, is_prime + LIMIT + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= LIMIT; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (int j = i * i; j <= LIMIT; j += i) {
                is_prime[j] = false;
            }
        }
    }
}

vector<pair<ll, ll>> prime_factorize(ll n) {
    vector<pair<ll, ll>> res;
    for (ll p : primes) {
        if (p * p > n) break;
        if (n % p == 0) {
            ll ex = 0;
            while (n % p == 0) {
                ++ex;
                n /= p;
            }
            res.push_back({p, ex});
        }
    }
    if (n > 1) res.push_back({n, 1});
    return res;
}

int main() {
    ll N;
    cin >> N;

    int cnt = 0;
    sieve();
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
