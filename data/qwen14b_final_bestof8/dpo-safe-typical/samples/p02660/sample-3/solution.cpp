#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Function to perform prime factorization
void prime_factorize(ll n, vector<pair<ll, ll>>& factors) {
    for (ll i = 2; i * i <= n; i++) {
        if (n % i != 0) continue;
        ll ex = 0;
        while (n % i == 0) {
            ++ex;
            n /= i;
        }
        factors.push_back({i, ex});
    }
    if (n != 1) factors.push_back({n, 1});
}

int main() {
    ll N;
    cin >> N;

    vector<pair<ll, ll>> factors;
    prime_factorize(N, factors);

    int cnt = 0;
    for (auto v : factors) {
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
