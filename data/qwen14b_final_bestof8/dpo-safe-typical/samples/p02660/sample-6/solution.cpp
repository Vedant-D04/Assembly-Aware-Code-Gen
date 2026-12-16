#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXP = 100000; // Maximum limit for prime numbers we will consider
bool sieve[MAXP+1];
vector<int> primes;

void initPrimes() {
    fill(sieve, sieve + MAXP + 1, true);
    sieve[0] = sieve[1] = false;
    for (int i = 2; i <= MAXP; ++i) {
        if (sieve[i]) {
            primes.push_back(i);
            for (int j = i * i; j <= MAXP; j += i) {
                sieve[j] = false;
            }
        }
    }
}

vector<pair<ll, int>> prime_factorize(ll n) {
    vector<pair<ll, int>> factors;
    for (int p : primes) {
        if (p > n) break;
        if (n % p == 0) {
            int count = 0;
            while (n % p == 0) {
                n /= p;
                count++;
            }
            factors.push_back({p, count});
        }
    }
    if (n > 1) {
        factors.push_back({n, 1});
    }
    return factors;
}

int main() {
    initPrimes();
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
