#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
using ll = long long;

vector<pair<ll, ll>> prime_factorize(ll n) {
    vector<pair<ll, ll>> res;
    for (ll i = 2; i * i <= n; ++i) {
        if (n % i == 0) {
            ll ex = 0;
            while (n % i == 0) {
                ++ex;
                n /= i;
            }
            res.emplace_back(i, ex);
        }
    }
    if (n != 1) res.emplace_back(n, 1);
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll N;
    cin >> N;

    int cnt = 0;
    for (auto [p, e] : prime_factorize(N)) {
        int k = 1;
        while (e >= k) {
            ++cnt;
            e -= k;
            ++k;
        }
    }

    cout << cnt << '\n';
    return 0;
}
