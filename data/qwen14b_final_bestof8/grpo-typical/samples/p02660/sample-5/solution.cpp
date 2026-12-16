#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<pair<ll, ll>> prime_factorize(ll n) {
    vector<pair<ll, ll>> res;
    for (ll i = 2; i * i <= n; i++) {
        if (n % i != 0) continue;
        ll ex = 0;
        while (n % i == 0) {
            ++ex;
            n /= i;
        }
        res.push_back({i, ex});
    }
    if (n != 1) res.push_back({n, 1});
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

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
