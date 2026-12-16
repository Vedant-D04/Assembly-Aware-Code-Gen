#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
using ll = long long;

// Inline function to check if a number is prime
inline bool is_prime(ll n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (ll i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// Function to perform prime factorization
vector<pair<ll, ll>> prime_factorize(ll n) {
    vector<pair<ll, ll>> res;
    for (ll i = 2; i * i <= n; i++) {
        if (is_prime(i) && n % i == 0) {
            ll ex = 0;
            while (n % i == 0) {
                ++ex;
                n /= i;
            }
            res.push_back({i, ex});
        }
    }
    if (n > 1) res.push_back({n, 1});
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
