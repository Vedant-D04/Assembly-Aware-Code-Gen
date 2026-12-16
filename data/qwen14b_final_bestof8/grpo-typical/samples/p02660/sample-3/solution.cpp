#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Function to perform prime factorization
vector<pair<ll, ll>> prime_factorize(ll n) {
    vector<pair<ll, ll>> res;
    
    // Check for number of 2s that divide n
    if (n % 2 == 0) {
        ll ex = 0;
        while (n % 2 == 0) {
            ++ex;
            n /= 2;
        }
        res.push_back({2, ex});
    }
    
    // Check for odd factors from 3 onwards
    for (ll i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            ll ex = 0;
            while (n % i == 0) {
                ++ex;
                n /= i;
            }
            res.push_back({i, ex});
        }
    }
    
    // If n is a prime number greater than 2
    if (n > 2) {
        res.push_back({n, 1});
    }
    
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll N;
    cin >> N;
    
    int cnt = 0;
    for (auto [p, e] : prime_factorize(N)) {
        int n = 1;
        while (e - n >= 0) {
            cnt++;
            e -= n;
            n++;
        }
    }
    
    cout << cnt << '\n';
    return 0;
}
