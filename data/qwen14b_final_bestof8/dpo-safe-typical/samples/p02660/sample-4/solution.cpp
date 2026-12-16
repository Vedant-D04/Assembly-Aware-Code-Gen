#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

typedef long long ll;

vector<pair<ll, ll>> prime_factorize(ll n) {
    vector<pair<ll, ll>> res;
    if (n % 2 == 0) {
        ll cnt = 0;
        while (n % 2 == 0) {
            n >>= 1;
            ++cnt;
        }
        res.push_back({2, cnt});
    }
    for (ll i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            ll cnt = 0;
            while (n % i == 0) {
                n /= i;
                ++cnt;
            }
            res.push_back({i, cnt});
        }
    }
    if (n > 2) {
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
