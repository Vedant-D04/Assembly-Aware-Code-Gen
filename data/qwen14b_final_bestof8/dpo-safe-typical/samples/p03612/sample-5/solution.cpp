#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    ll n;
    cin >> n;
    vector<ll> a(n);
    for (ll i = 0; i < n; ++i) {
        cin >> a[i];
    }
    ll ans = 0;
    for (ll i = 0; i < n; ++i) {
        if (a[i] != i + 1) {
            ll j = i;
            while (a[j] != i + 1) {
                ++j;
            }
            while (j > i) {
                swap(a[j], a[j - 1]);
                --j;
                ++ans;
            }
        }
    }
    cout << ans;
    return 0;
}
