#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, k;
    cin >> n >> k;
    vector<ll> a(n);
    for (auto &x : a) cin >> x;

    vector<ll> prefix_mod(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        prefix_mod[i + 1] = (prefix_mod[i] + a[i]) % k;
    }

    map<ll, ll> freq;
    ll ans = 0;
    for (int i = 0; i <= n; ++i) {
        auto it = freq.find((prefix_mod[i] - i + k) % k);
        if (it != freq.end()) {
            ans += it->second;
        }
        freq[prefix_mod[i]]++;
    }

    cout << ans << '\n';
}
